import java.io.*;
import java.net.URI;
import java.net.http.*;
import java.nio.ByteBuffer;
import java.nio.charset.StandardCharsets;
import java.time.Instant;
import java.time.format.DateTimeFormatter;
import java.time.Duration;
import java.util.*;

import org.apache.arrow.memory.BufferAllocator;
import org.apache.arrow.memory.RootAllocator;
import org.apache.arrow.vector.VectorSchemaRoot;
import org.apache.arrow.vector.FieldVector;
import org.apache.arrow.vector.ipc.ArrowStreamReader;
import org.apache.arrow.vector.types.Types;
import org.apache.arrow.vector.types.pojo.Field;
import org.apache.arrow.vector.types.pojo.Schema;

import com.github.luben.zstd.ZstdInputStream;

/**
 * Demonstrates retrieving an Arrow IPC stream over HTTP (optionally zstd-compressed),
 * decoding it with Apache Arrow Java, and pretty-printing record batches.
 */
public final class ArrowFormatRetrievalExample {

    /**
     * InputStream wrapper that prevents downstream consumers from closing the underlying stream.
     * <p>
     * This is useful when you need to create multiple Arrow readers over the same HTTP stream.
     */
    static final class NonClosingInputStream extends FilterInputStream {
        NonClosingInputStream(InputStream in) {
            super(in);
        }

        @Override
        public void close() throws IOException {
            // Intentionally no-op. The outer try-with-resources owns the real stream lifecycle.
        }
    }

    /**
     * Escapes a string for safe console/log display.
     * Control characters become visible escape sequences (e.g. {@code \n}, {@code \r}, {@code \t})
     * or {@code \\uXXXX}.
     */
    static String escapeForDisplay(String s) {
        StringBuilder sb = new StringBuilder(s.length());
        for (int i = 0; i < s.length(); i++) {
            char ch = s.charAt(i);
            switch (ch) {
                case '\\': sb.append("\\\\"); break;
                case '\r': sb.append("\\r"); break;
                case '\n': sb.append("\\n"); break;
                case '\t': sb.append("\\t"); break;
                default:
                    if (Character.isISOControl(ch)) sb.append(String.format("\\u%04X", (int) ch));
                    else sb.append(ch);
                    break;
            }
        }
        return sb.toString();
    }

    /**
     * Returns true if the string is mostly printable (few control characters), using a custom threshold.
     */
    static boolean isMostlyPrintable(String s, double threshold) {
        if (s.isEmpty()) return true;

        int printable = 0;
        for (int i = 0; i < s.length(); i++) {
            char ch = s.charAt(i);
            if (!Character.isISOControl(ch) || ch == '\r' || ch == '\n' || ch == '\t') {
                printable++;
            }
        }
        return printable >= (int) Math.ceil(s.length() * threshold);
    }

    /**
     * Returns true if the string is mostly printable using the default threshold.
     */
    static boolean isMostlyPrintable(String s) {
        return isMostlyPrintable(s, 0.85);
    }

    /**
     * Converts raw bytes into a human-friendly representation:
     * tries UTF-8 if it looks printable, otherwise shows escaped hex bytes.
     */
    static String bytesToCharString(byte[] bytes, int maxBytes) {
        if (bytes == null || bytes.length == 0) return "";

        int len = Math.min(bytes.length, maxBytes);
        byte[] slice = Arrays.copyOf(bytes, len);

        String utf8;
        try {
            utf8 = new String(slice, StandardCharsets.UTF_8);
        } catch (Exception ex) {
            utf8 = "";
        }

        if (!utf8.isEmpty() && isMostlyPrintable(utf8)) {
            return "\"" + escapeForDisplay(utf8) + "\"" + (bytes.length > maxBytes ? "..." : "");
        }

        StringBuilder sb = new StringBuilder(len * 4 + 10);
        sb.append('"');
        for (byte b : slice) {
            int ub = b & 0xFF;
            char ch = (char) ub;
            if (ch >= ' ' && ch <= '~' && ch != '"' && ch != '\\') {
                sb.append(ch);
            } else if (ch == '"') {
                sb.append("\\\"");
            } else if (ch == '\\') {
                sb.append("\\\\");
            } else if (ub == '\n') {
                sb.append("\\n");
            } else if (ub == '\r') {
                sb.append("\\r");
            } else if (ub == '\t') {
                sb.append("\\t");
            } else {
                sb.append(String.format("\\x%02X", ub));
            }
        }
        sb.append('"');
        if (bytes.length > maxBytes) sb.append("...");
        return sb.toString();
    }

    /**
     * Convenience overload of {@link #bytesToCharString(byte[], int)} with a default max length.
     */
    static String bytesToCharString(byte[] bytes) {
        return bytesToCharString(bytes, 256);
    }

    /**
     * Detects OneTick timestamp encoding via Arrow field metadata (TIMESTAMP_TYPE = NANO|MILLI).
     *
     * @param field Arrow field whose metadata may contain a OneTick timestamp marker
     * @param outTypeUpper output buffer that receives "NANO" or "MILLI" on success
     * @return true if OneTick timestamp metadata was found and recognized
     */
    static boolean tryGetOneTickTimestampType(Field field, StringBuilder outTypeUpper) {
        outTypeUpper.setLength(0);

        Map<String, String> md = field.getMetadata();
        if (md == null) return false;

        String v = md.get("TIMESTAMP_TYPE");
        if (v == null || v.trim().isEmpty()) return false;

        v = v.trim();
        if (v.equalsIgnoreCase("NANO") || v.equalsIgnoreCase("MILLI")) {
            outTypeUpper.append(v.toUpperCase(Locale.ROOT));
            return true;
        }
        return false;
    }

    /**
     * Converts a OneTick timestamp value (epoch millis or epoch nanos) into an ISO-8601 UTC string.
     */
    static String oneTickTimestampToString(long raw, String timestampTypeUpper) {
        if ("MILLI".equals(timestampTypeUpper)) {
            Instant inst = Instant.ofEpochMilli(raw);
            return DateTimeFormatter.ISO_INSTANT.format(inst);
        }
        if ("NANO".equals(timestampTypeUpper)) {
            long seconds = Math.floorDiv(raw, 1_000_000_000L);
            long nanos = Math.floorMod(raw, 1_000_000_000L);
            Instant inst = Instant.ofEpochSecond(seconds, nanos);
            return DateTimeFormatter.ISO_INSTANT.format(inst);
        }
        return Long.toString(raw);
    }

    /**
     * Reads a cell value at (columnIndex, rowIndex) from an Arrow record batch and formats it.
     * Applies OneTick timestamp conversion when metadata indicates it.
     */
    static String getRecordBatchValueAsString(VectorSchemaRoot root, int columnIndex, int rowIndex) {
        Field field = root.getSchema().getFields().get(columnIndex);
        FieldVector vector = root.getVector(columnIndex);

        if (vector.isNull(rowIndex)) return "null";

        StringBuilder tsType = new StringBuilder();
        if (vector.getMinorType() == Types.MinorType.BIGINT && tryGetOneTickTimestampType(field, tsType)) {
            Object obj = vector.getObject(rowIndex);
            if (obj instanceof Long l) {
                return oneTickTimestampToString(l, tsType.toString());
            }
        }

        return getValueAsString(vector, rowIndex);
    }

    /**
     * Generic conversion of a vector element to a display string.
     * Handles common Arrow-to-Java value shapes returned by {@code vector.getObject()}.
     */
    static String getValueAsString(FieldVector vector, int index) {
        if (vector.isNull(index)) return "null";

        Object v = vector.getObject(index);
        if (v == null) return "null";

        if (v instanceof byte[] bytes) {
            return bytesToCharString(bytes);
        }
        if (v instanceof ByteBuffer bb) {
            byte[] bytes = new byte[bb.remaining()];
            bb.slice().get(bytes);
            return bytesToCharString(bytes);
        }
        if (v instanceof List<?> list) {
            List<String> parts = new ArrayList<>(list.size());
            for (Object item : list) parts.add(item == null ? "null" : item.toString());
            return "[" + String.join(", ", parts) + "]";
        }
        return v.toString();
    }

    /**
     * Pretty-prints a {@link VectorSchemaRoot} as a simple table, limiting rows for console readability.
     */
    static String recordBatchToString(VectorSchemaRoot root, int maxRows) {
        StringBuilder sb = new StringBuilder();

        sb.append("=== RecordBatch ===\n");
        sb.append("Rows: ").append(root.getRowCount()).append('\n');
        sb.append("Schema:\n");

        Schema schema = root.getSchema();
        List<Field> fields = schema.getFields();

        StringBuilder tsType = new StringBuilder();
        for (int i = 0; i < fields.size(); i++) {
            Field f = fields.get(i);
            if (tryGetOneTickTimestampType(f, tsType) && f.getType().getTypeID().name().equalsIgnoreCase("Int")) {
                sb.append("  [").append(i).append("] ").append(f.getName()).append(" : ").append(f.getType())
                  .append(" (OneTick timestamp: ").append(tsType).append(")\n");
            } else {
                sb.append("  [").append(i).append("] ").append(f.getName()).append(" : ").append(f.getType()).append('\n');
            }
        }

        sb.append('\n');
        sb.append("=== Data ===\n");

        int rowCount = root.getRowCount();
        int rowsToPrint = Math.min(rowCount, maxRows);
        int colCount = fields.size();

        String[] colNames = fields.stream().map(Field::getName).toArray(String[]::new);
        int[] widths = new int[colCount];
        for (int c = 0; c < colCount; c++) widths[c] = Math.max(colNames[c].length(), 4);

        for (int r = 0; r < rowsToPrint; r++) {
            for (int c = 0; c < colCount; c++) {
                String cell = getRecordBatchValueAsString(root, c, r);
                widths[c] = Math.min(80, Math.max(widths[c], cell.length()));
            }
        }

        sb.append("| ");
        for (int c = 0; c < colCount; c++) {
            sb.append(padRight(colNames[c], widths[c]));
            sb.append(c == colCount - 1 ? " |\n" : " | ");
        }

        sb.append("|-");
        for (int c = 0; c < colCount; c++) {
            sb.append("-".repeat(widths[c]));
            sb.append(c == colCount - 1 ? "-|\n" : "-|-");
        }

        for (int r = 0; r < rowsToPrint; r++) {
            sb.append("| ");
            for (int c = 0; c < colCount; c++) {
                String cell = getRecordBatchValueAsString(root, c, r);
                if (cell.length() > widths[c]) {
                    int keep = Math.max(0, widths[c] - 3);
                    cell = cell.substring(0, keep) + "...";
                }
                sb.append(padRight(cell, widths[c]));
                sb.append(c == colCount - 1 ? " |\n" : " | ");
            }
        }

        if (rowCount > rowsToPrint) {
            sb.append("... (").append(rowCount - rowsToPrint).append(" more rows)\n");
        }

        return sb.toString();
    }

    /**
     * Pads a string on the right with spaces up to {@code width}.
     */
    static String padRight(String s, int width) {
        if (s.length() >= width) return s;
        return s + " ".repeat(width - s.length());
    }

    /**
     * Builds the HTTP request body for the OneTick REST endpoint.
     * When {@code bsTimeMsec} is provided, the request is treated as a CEP/running query.
     */
    static HttpRequest buildRequest(URI uri, Integer bsTimeMsec, boolean useZstdCompression) {
        Map<String, Object> payload = new LinkedHashMap<>();
        payload.put("response", "arrow");
        payload.put("query_type", "otq");
        payload.put("otq", "...");
        payload.put("sub_query", "Graph_1");
        payload.put("bs_ticks", "100");
        payload.put("timezone", "GMT");

        if (useZstdCompression) payload.put("compression", "zstd");

        if (bsTimeMsec != null) {
            payload.put("running_query", "true");
            payload.put("bs_time_msec", bsTimeMsec.toString());
        }

        String json = toJson(payload);

        return HttpRequest.newBuilder(uri)
                .header("Content-Type", "application/json")
                .POST(HttpRequest.BodyPublishers.ofString(json, StandardCharsets.UTF_8))
                .build();
    }

    /**
     * Adds Basic Auth to the provided request builder.
     */
    static void addBasicAuth(HttpRequest.Builder builder, String user, String password) {
        String auth = Base64.getEncoder().encodeToString((user + ":" + password).getBytes(StandardCharsets.US_ASCII));
        builder.header("Authorization", "Basic " + auth);
    }

    /**
     * Minimal JSON serializer for a flat map of string-ish values.
     */
    static String toJson(Map<String, Object> map) {
        StringBuilder sb = new StringBuilder();
        sb.append('{');
        boolean first = true;
        for (var e : map.entrySet()) {
            if (!first) sb.append(',');
            first = false;
            sb.append('"').append(escapeJson(e.getKey())).append('"').append(':');
            Object v = e.getValue();
            if (v == null) sb.append("null");
            else sb.append('"').append(escapeJson(String.valueOf(v))).append('"');
        }
        sb.append('}');
        return sb.toString();
    }

    /**
     * Escapes backslashes and quotes for the tiny JSON builder used by this example.
     */
    static String escapeJson(String s) {
        return s.replace("\\", "\\\\").replace("\"", "\\\"");
    }

    /**
     * Sends the request, optionally zstd-decompresses the response, reads Arrow IPC stream segments,
     * and prints each record batch to console and to {@code outputPath}.
     * <p>
     * In CEP mode ({@code bsTimeMsec != null}), if a segment contains no batches, the reader sleeps
     * for {@code bsTimeMsec} and then retries (mirrors typical server flush cadence).
     */
    static void sendRequestAndPrintResponseArrow(
            URI uri,
            String outputPath,
            boolean useZstdCompression,
            Integer bsTimeMsec,
            int readSizeBytes
    ) throws Exception {

        boolean isCep = bsTimeMsec != null;
        if (isCep && bsTimeMsec <= 0) throw new IllegalArgumentException("CEP mode requires positive bsTimeMsec.");

        HttpClient client = HttpClient.newBuilder()
                .connectTimeout(Duration.ofSeconds(30))
                .build();

        HttpRequest reqBase = buildRequest(uri, bsTimeMsec, useZstdCompression);
        HttpRequest.Builder reqBuilder = HttpRequest.newBuilder(reqBase.uri())
                .method(reqBase.method(), reqBase.bodyPublisher().orElseThrow())
                .header("Content-Type", "application/json");
        addBasicAuth(reqBuilder, "tomcat", "tomcat");
        HttpRequest request = reqBuilder.build();

        HttpResponse<InputStream> response = client.send(request, HttpResponse.BodyHandlers.ofInputStream());
        if (response.statusCode() / 100 != 2) throw new IOException("HTTP " + response.statusCode());

        try (InputStream responseStream = response.body();
             Writer out = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(outputPath), StandardCharsets.UTF_8));
             BufferAllocator allocator = new RootAllocator(Long.MAX_VALUE)) {

            if (isCep) {
                System.out.println("CEP mode enabled. Waiting for " + (useZstdCompression ? "zstd" : "plain")
                        + " stream (server flush interval bs_time_msec=" + bsTimeMsec + ")...");
            }

            InputStream input = useZstdCompression ? new ZstdInputStream(responseStream) : responseStream;

            while (true) {
                boolean readAnyInThisSegment = false;
                try (ArrowStreamReader reader = new ArrowStreamReader(new NonClosingInputStream(input), allocator)) {
                    final VectorSchemaRoot root;
                    try {
                        root = reader.getVectorSchemaRoot();
                    } catch (IOException eof) {
                        String msg = eof.getMessage();
                        if (msg != null && (msg.contains("Missing schema") || msg.contains("Unexpected end of input"))) {
                            break;
                        }
                        throw eof;
                    }
                    while (reader.loadNextBatch()) {
                        readAnyInThisSegment = true;
                        String pretty = recordBatchToString(root, 20);
                        System.out.println(pretty);
                        out.write(pretty);
                        out.write(System.lineSeparator());
                        out.flush();
                    }
                }

                if (readAnyInThisSegment) {
                    continue;
                }

                if (isCep) {
                    Thread.sleep(bsTimeMsec);
                    continue;
                }

                break;
            }

            System.out.println("END_OF_STREAM");

            if (useZstdCompression) {
                input.close();
            }
        }
    }

    /**
     * Program entry point: configures endpoint/output and runs a single request.
     */
    public static void main(String[] args) throws Exception {
        // Arrow REST endpoint (OneTick/omdwebapi). Update host/port, IE http://localhost:16982, to match your server.
        URI uri = new URI("<Insert host/port here>/omdwebapi/rest");
        // Output file for the pretty-printed RecordBatches.
        String outputPath = "<Insert your path here>/arrow_output.txt";

        sendRequestAndPrintResponseArrow(
                uri,
                outputPath,
                /*useZstdCompression*/ false,
                /*bsTimeMsec*/ null,
                /*readSizeBytes*/ 256 * 1024
        );
    }
}

using Apache.Arrow;
using Apache.Arrow.Arrays;
using Apache.Arrow.Ipc;
using System.IO.Pipelines;
using System.Text;
using System.Text.Json;

// Escapes a string so it can be safely displayed in logs/console output.
// Control characters are represented using common escape sequences (e.g., \n, \r, \t) or \uXXXX.
static string EscapeForDisplay(string s)
{
    var sb = new StringBuilder(s.Length);
    foreach (var ch in s)
    {
        sb.Append(ch switch
        {
            '\\' => "\\\\",
            '\r' => "\\r",
            '\n' => "\\n",
            '\t' => "\\t",
            _ when char.IsControl(ch) => $"\\u{(int)ch:X4}",
            _ => ch.ToString()
        });
    }
    return sb.ToString();
}

// Checks whether a string is mostly printable (i.e., contains few control characters).
// Useful for deciding whether to show bytes as UTF-8 text vs. hex escapes.
static bool IsMostlyPrintable(string s, double threshold = 0.85)
{
    if (s.Length == 0)
    {
        return true;
    }

    int printable = 0;
    foreach (var ch in s)
    {
        if (!char.IsControl(ch) || ch is '\r' or '\n' or '\t')
        {
            printable++;
        }
    }

    return printable >= s.Length * threshold;
}

// Converts a byte span into a printable string representation.
// Attempts UTF-8 decoding first; if the result is not mostly printable, falls back to escaped \xNN bytes.
static string BytesToCharString(ReadOnlySpan<byte> bytes, int maxBytes = 256)
{
    if (bytes.IsEmpty)
    {
        return "";
    }

    var slice = bytes[..Math.Min(bytes.Length, maxBytes)];

    // Try UTF-8 first.
    string utf8;
    try
    {
        utf8 = Encoding.UTF8.GetString(slice);
    }
    catch
    {
        utf8 = string.Empty;
    }

    if (!string.IsNullOrEmpty(utf8) && IsMostlyPrintable(utf8))
    {
        return "\"" + EscapeForDisplay(utf8) + "\"" + (bytes.Length > maxBytes ? "..." : "");
    }

    // Fallback: show bytes as escaped \xNN sequences.
    var sb = new StringBuilder(slice.Length * 4 + 10);
    sb.Append('"');
    foreach (var b in slice)
    {
        var ch = (char)b;
        if (ch is >= ' ' and <= '~' && ch != '"' && ch != '\\')
        {
            sb.Append(ch);
        }
        else if (ch == '"')
        {
            sb.Append("\\\"");
        }
        else if (ch == '\\')
        {
            sb.Append("\\\\");
        }
        else if (b == (byte)'\n')
        {
            sb.Append("\\n");
        }
        else if (b == (byte)'\r')
        {
            sb.Append("\\r");
        }
        else if (b == (byte)'\t')
        {
            sb.Append("\\t");
        }
        else
        {
            sb.Append($"\\x{b:X2}");
        }
    }
    sb.Append('"');

    if (bytes.Length > maxBytes)
    {
        sb.Append("...");
    }

    return sb.ToString();
}

// Returns true if the field is a OneTick timestamp stored as Int64 with metadata.
static bool TryGetOneTickTimestampType(Field field, out string timestampType)
{
    timestampType = string.Empty;

    if (field.Metadata is null)
    {
        return false;
    }

    if (!field.Metadata.TryGetValue("TIMESTAMP_TYPE", out var value) || string.IsNullOrWhiteSpace(value))
    {
        return false;
    }

    value = value.Trim();
    if (value.Equals("NANO", StringComparison.OrdinalIgnoreCase) || value.Equals("MILLI", StringComparison.OrdinalIgnoreCase))
    {
        timestampType = value.ToUpperInvariant();
        return true;
    }

    return false;
}

// Converts OneTick timestamp int64 values (epoch in MILLI or NANO) to a printable UTC DateTimeOffset string.
static string OneTickTimestampToString(long raw, string timestampType)
{
    if (timestampType == "MILLI")
    {
        var dto = DateTimeOffset.FromUnixTimeMilliseconds(raw);
        return dto.ToUniversalTime().ToString("O");
    }

    if (timestampType == "NANO")
    {
        long ticksSinceEpoch = raw / 100;
        long leftoverNanos = raw % 100;

        var dto = DateTimeOffset.UnixEpoch.AddTicks(ticksSinceEpoch);

        if (leftoverNanos != 0)
        {
            return dto.ToUniversalTime().ToString("O") + $"(+{leftoverNanos}ns)";
        }

        return dto.ToUniversalTime().ToString("O");
    }

    return raw.ToString();
}

// Gets a single value from a RecordBatch at (columnIndex, rowIndex), applying OneTick timestamp conversion when applicable.
static string GetRecordBatchValueAsString(RecordBatch batch, int columnIndex, int rowIndex)
{
    var field = batch.Schema.GetFieldByIndex(columnIndex);
    var column = batch.Column(columnIndex);

    if (column is Int64Array i64 && TryGetOneTickTimestampType(field, out var tsType))
    {
        var raw = i64.GetValue(rowIndex)!.Value;
        return OneTickTimestampToString(raw, tsType);
    }

    return GetValueAsString(column, rowIndex);
}

// Gets a single value from an Arrow array as a string for display.
static string GetValueAsString(IArrowArray array, int index)
{
    return array switch
    {
        Int8Array a => a.GetValue(index).Value.ToString(),
        Int16Array a => a.GetValue(index).Value.ToString(),
        Int32Array a => a.GetValue(index).Value.ToString(),
        Int64Array a => a.GetValue(index).Value.ToString(),
        UInt8Array a => a.GetValue(index).Value.ToString(),
        UInt16Array a => a.GetValue(index).Value.ToString(),
        UInt32Array a => a.GetValue(index).Value.ToString(),
        UInt64Array a => a.GetValue(index).Value.ToString(),

        FloatArray a => a.GetValue(index).Value.ToString("G"),
        DoubleArray a => a.GetValue(index).Value.ToString("G"),

        StringArray a => a.GetString(index) ?? "",

        BinaryArray a => BytesToCharString(a.GetBytes(index)),
        FixedSizeBinaryArray a => BytesToCharString(a.GetBytes(index)),

        ListArray a => GetListValueAsString(a, index),

        _ => $"<{array.Data.DataType}>"
    };
}

// Formats an Arrow RecordBatch into a human-readable multi-line text (debug/inspection).
static string RecordBatchToString(RecordBatch batch, int maxRows = 20)
{
    var sb = new StringBuilder();

    sb.AppendLine("=== RecordBatch ===");
    sb.AppendLine($"Rows: {batch.Length}");
    sb.AppendLine("Schema:");

    for (int i = 0; i < batch.Schema.FieldsList.Count; i++)
    {
        var field = batch.Schema.FieldsList[i];
        if (TryGetOneTickTimestampType(field, out var tsType) && field.DataType is Apache.Arrow.Types.Int64Type)
        {
            sb.AppendLine($"  [{i}] {field.Name} : {field.DataType} (OneTick timestamp: {tsType})");
        }
        else
        {
            sb.AppendLine($"  [{i}] {field.Name} : {field.DataType}");
        }
    }

    sb.AppendLine();

    sb.AppendLine("=== Data ===");
    int rowsToPrint = Math.Min(batch.Length, maxRows);

    var colNames = batch.Schema.FieldsList.Select(f => f.Name).ToArray();
    var widths = new int[batch.ColumnCount];

    for (int c = 0; c < batch.ColumnCount; c++)
    {
        widths[c] = Math.Max(colNames[c].Length, 4);
    }

    for (int r = 0; r < rowsToPrint; r++)
    {
        for (int c = 0; c < batch.ColumnCount; c++)
        {
            var cell = GetRecordBatchValueAsString(batch, c, r);
            widths[c] = Math.Min(80, Math.Max(widths[c], cell.Length));
        }
    }

    sb.Append("| ");
    for (int c = 0; c < batch.ColumnCount; c++)
    {
        sb.Append(colNames[c].PadRight(widths[c]));
        sb.Append(c == batch.ColumnCount - 1 ? " |" : " | ");
    }
    sb.AppendLine();

    sb.Append("|-");
    for (int c = 0; c < batch.ColumnCount; c++)
    {
        sb.Append(new string('-', widths[c]));
        sb.Append(c == batch.ColumnCount - 1 ? "-|" : "-|-");
    }
    sb.AppendLine();

    for (int r = 0; r < rowsToPrint; r++)
    {
        sb.Append("| ");
        for (int c = 0; c < batch.ColumnCount; c++)
        {
            var cell = GetRecordBatchValueAsString(batch, c, r);
            if (cell.Length > widths[c])
                cell = cell[..Math.Max(0, widths[c] - 3)] + "...";
            
            sb.Append(cell.PadRight(widths[c]));
            sb.Append(c == batch.ColumnCount - 1 ? " |" : " | ");
        }
        sb.AppendLine();
    }

    if (batch.Length > rowsToPrint)
    {
        sb.AppendLine($"... ({batch.Length - rowsToPrint} more rows)");
    }

    return sb.ToString();
}

// Formats a single list value from an Arrow ListArray.
static string GetListValueAsString(ListArray list, int index)
{
    var offset = list.ValueOffsets[index];
    var length = list.ValueOffsets[index + 1] - offset;

    var values = new List<string>(length);
    for (int i = 0; i < length; i++)
    {
        values.Add(GetValueAsString(list.Values, offset + i));
    }

    return "[" + string.Join(", ", values) + "]";
}

// Builds an HTTP POST request to call the Arrow endpoint.
// - If bsTimeMsec is provided, enables running query (CEP) mode.
// - If useZstdCompression is true, requests zstd-compressed payload.
static HttpRequestMessage BuildRequest(Uri uri, int? bsTimeMsec = null, bool useZstdCompression = true)
{
    var payloadObj = new Dictionary<string, object?>
    {
        ["response"] = "arrow",
        ["query_type"] = "otq",
        ["otq"] = "...",
        ["sub_query"] = "Graph_1",
        ["bs_ticks"] = "100",
        ["timezone"] = "EDT5EST"
    };

    if (useZstdCompression)
    {
        payloadObj["compression"] = "zstd";
    }

    if (bsTimeMsec is not null)
    {
        payloadObj["running_query"] = "true";
        payloadObj["bs_time_msec"] = bsTimeMsec.Value.ToString();
    }

    var payload = JsonSerializer.Serialize(payloadObj);

    var content = new StringContent(payload, Encoding.UTF8);
    content.Headers.Clear();
    content.Headers.Add("Content-Type", "application/json");

    return new HttpRequestMessage(HttpMethod.Post, uri)
    {
        Content = content
    };
}

// Adds HTTP Basic Authentication header to an HttpClient.
static void AddBasicAuth(HttpClient client, string user, string password)
{
    var auth = Convert.ToBase64String(Encoding.ASCII.GetBytes($"{user}:{password}"));
    client.DefaultRequestHeaders.Remove("Authorization");
    client.DefaultRequestHeaders.Add("Authorization", $"Basic {auth}");
}

// Sends an Arrow request and processes the response incrementally as record batches.
// Supports:
// - Plain or zstd-compressed response bodies.
// - Finite queries or CEP (running query) mode (when bsTimeMsec is provided).
static async Task SendRequestAndPrintResponse_ArrowAsync(
    Uri uri,
    string outputPath,
    bool useZstdCompression,
    int? bsTimeMsec,
    int readSize = 256 * 1024,
    CancellationToken cancellationToken = default)
{
    bool isCep = bsTimeMsec is not null;
    if (isCep && bsTimeMsec <= 0)
    {
        throw new ArgumentOutOfRangeException(nameof(bsTimeMsec), "CEP mode requires a positive bsTimeMsec.");
    }

    using var client = new HttpClient
    {
        Timeout = Timeout.InfiniteTimeSpan
    };
    AddBasicAuth(client, "tomcat", "tomcat");

    using var request = BuildRequest(uri, bsTimeMsec: bsTimeMsec, useZstdCompression: useZstdCompression);
    using var response = await client.SendAsync(request, HttpCompletionOption.ResponseHeadersRead, cancellationToken);
    response.EnsureSuccessStatusCode();

    await using var responseStream = await response.Content.ReadAsStreamAsync(cancellationToken);
    await using var output = new StreamWriter(outputPath);

    if (isCep)
    {
        Console.WriteLine($"CEP mode enabled. Waiting for {(useZstdCompression ? "zstd" : "plain")} stream (server flush interval bs_time_msec={bsTimeMsec})...");
    }

    var pipe = new Pipe(new PipeOptions(
        pauseWriterThreshold: 4 * 1024 * 1024,
        resumeWriterThreshold: 2 * 1024 * 1024));

    var producer = Task.Run(async () =>
    {
        Stream? input = null;
        try
        {
            input = useZstdCompression ? new ZstdSharp.DecompressionStream(responseStream) : responseStream;

            while (true)
            {
                Memory<byte> dest = pipe.Writer.GetMemory(readSize);
                int read = await input.ReadAsync(dest, cancellationToken);
                if (read == 0)
                {
                    break;
                }

                pipe.Writer.Advance(read);

                var flush = await pipe.Writer.FlushAsync(cancellationToken);
                if (flush.IsCompleted || flush.IsCanceled)
                {
                    break;
                }
            }

            await pipe.Writer.CompleteAsync();
        }
        catch (Exception ex)
        {
            await pipe.Writer.CompleteAsync(ex);
        }
        finally
        {
            if (useZstdCompression)
            {
                await input!.DisposeAsync();
            }
        }
    }, cancellationToken);

    try
    {
        await using var arrowStream = pipe.Reader.AsStream(leaveOpen: true);

        while (!cancellationToken.IsCancellationRequested)
        {
            using var reader = new ArrowStreamReader(arrowStream);

            bool readAnyInThisSegment = false;

            while (true)
            {
                RecordBatch? batch;
                try
                {
                    batch = reader.ReadNextRecordBatch();
                }
                catch (InvalidOperationException)
                {
                    return;
                }

                if (batch is null)
                {
                    break;
                }

                readAnyInThisSegment = true;

                var pretty = RecordBatchToString(batch);
                Console.WriteLine(pretty);
                await output.WriteLineAsync(pretty);
                await output.FlushAsync();
            }

            if (readAnyInThisSegment)
            {
                continue;
            }

            if (producer.IsCompleted)
            {
                Console.WriteLine("END_OF_STREAM");
                break;
            }

            await Task.Delay(isCep ? bsTimeMsec!.Value : 10, cancellationToken);
        }
    }
    finally
    {
        await producer;
        await pipe.Reader.CompleteAsync();
    }
}

// Arrow REST endpoint (OneTick/omdwebapi). Update host/port, IE http://localhost:16982, to match your server.
var uri = new Uri("<Insert host/port here>/omdwebapi/rest");

// Output file for the pretty-printed RecordBatches.
var outputPath = "<Insert your path here>/arrow_output.txt";

try
{
    await SendRequestAndPrintResponse_ArrowAsync(uri, outputPath, useZstdCompression: true, bsTimeMsec: null, readSize: 256 * 1024);
}
catch (Exception ex)
{
    Console.WriteLine(ex);
}

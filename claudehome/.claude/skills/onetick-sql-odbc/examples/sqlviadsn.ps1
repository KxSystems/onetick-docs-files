$sql = "SELECT * FROM OTQ_CHAIN.""FIRST_TICK,TABLE(FIELDS='BUILD string[64]',KEEP_INPUT_FIELDS=true),SHOW_TICK_DESCRIPTOR;TRD"" WHERE SYMBOL_NAME = 'MYDB::A' AND start_time = '2026-11-06 00:00 GMT' AND end_time = '2026-11-07 00:00 GMT'"
$c = New-Object System.Data.Odbc.OdbcConnection 'DSN=OMD64ODBC'; $c.Open()
$cmd = $c.CreateCommand(); $cmd.CommandText = $sql; $cmd.CommandTimeout = 300
$r = $cmd.ExecuteReader()
$rows = while ($r.Read()) { $o=[ordered]@{}; for($i=0;$i -lt $r.FieldCount;$i++){ $o[$r.GetName($i)]=$r.GetValue($i) }; [pscustomobject]$o }
$c.Close()
$rows | Format-Table -AutoSize
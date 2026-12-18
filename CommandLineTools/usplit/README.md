(c) Ed Trager 2026.12.17

usplit is a tool to split large files into multiple smaller files.
Usually it is used to split data files in comma, tab, or pipe delimited formats.
To facilitate this use case, the `-h` option can be used to copy the header row
out to every smaller file. The `-r` option can be used to specify the number of
data rows per file (not counting the header row, which adds one row per file when
the `-h` option has been specified).





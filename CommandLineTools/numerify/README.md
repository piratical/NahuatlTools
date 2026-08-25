`numerify` is a simple utility to add line numbers to a file.
Output is printed to `stdout`.

The utility scans the first line of the file to see if a
delimiter is present (':' , ';' , TAB, '|' , or ',' ).
The comma has the least precedence.  If none of the set
delimiters is present, then a space is used to separate the
line numbers from the content line.

If an optional <header_title> is provided, then the 
first line will print the <header_title> and the number 1
will be printed on the second line.

If no header title is provided, the file is assumed to have
no headers, so the number 1 will be printed on the first line.

Sequential numbers are then printed on subsequent lines as
one would expect.



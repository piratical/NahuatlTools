#include <sstream>
#include <string>
#include <fstream>
#include <iostream>

/////////////////////////////////////
//
// get_delimiter
//
/////////////////////////////////////
char get_delimiter(const std::string s) {

	int comma_count     = 0;
	int tab_count       = 0;
	int pipe_count      = 0;
	int semicolon_count = 0;
	int colon_count     = 0;

	for (int i = 0; i < s.size(); i++){
		if (s[i] == ',' ) comma_count++;
		if (s[i] == '\t') tab_count++;
		if (s[i] == '|' ) pipe_count++;
		if (s[i] == ';' ) semicolon_count++;
		if (s[i] == ':' ) colon_count++;
	}
  	
	if      (colon_count)     return ':';
	else if (semicolon_count) return ';';
	else if (pipe_count)      return '|';
	else if (tab_count)       return '\t';
        else if (comma_count)     return ',';
	else                      return ' ';
}

////////////////////////////////////////
//
// main
//
////////////////////////////////////////
int main(int argc, const char *argv[]){
	if(argc<2){
		std::cerr << "numerify is copyright (c) 2026 by Ed Trager and released under GPL 2.0." << std::endl;
		std::cerr << "Adds a column of line numbers to a file, with an optional column header" << std::endl;
		std::cerr << "Usage: numerify file <header_title>" << std::endl;
		std::cerr << "  <header_title> is optional:" << std::endl;
		std::cerr << "     * WITHOUT <header_title>, the first line will be numbered 1" << std::endl;
		std::cerr << "     * WITH    <header_title>, the first line will be labeled with <header_title>" << std::endl;
		std::cerr << "       and the second line will be numbered 1" << std::endl;

		exit(1);
	}
	bool printHeader=false;
	std::string header;
	if(argc==3){
		printHeader = true;
		header      = argv[2];
	}
	
	std::ifstream file1(argv[1]);
	std::string line1;

	std::string delimiter;

	int count=1;

	if( printHeader ){
		count=0;
	}
	
	// get the first line of the file:
	std::getline(file1,line1);
	// get the delimiter in the first line:
        delimiter = get_delimiter(line1);
	std::cerr << "File delimiter appears to be '" << delimiter << "' ..." << std::endl;

	// Write out the first line:
	if ( printHeader ){
		std::cout << header << delimiter << line1 << std::endl;
	} else {
		std::cout << count  << delimiter << line1 << std::endl;
        }
	// increment counter for the next line:
	count++;

	// continue reading the rest of the file:
	while (std::getline(file1, line1)){
		// print the line:
		std::cout << count  << delimiter << line1 << std::endl;
		// increment counter:
		count++;
	}
	return 0;
}


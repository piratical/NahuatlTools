#include <sstream>
#include <string>
#include <fstream>
#include <iostream>

int main(int argc, const char *argv[]){
	if(argc<3){
		std::cerr << "umerge is copyright (c) 2026 by Ed Trager and released under GPL 2.0." << std::endl;
		std::cerr << "Usage: umerge [-c|-t|-p] file1 file2 <optional_prefix>" << std::endl;
    std::cerr << "       Optional option is one of the following:" << std::endl;
    std::cerr << "         -c : use a COMMA as the delimiter" << std::endl;
    std::cerr << "         -t : use a TAB   as the delimiter" << std::endl;
    std::cerr << "         -p : use a PIPE  as the delimiter (default)" << std::endl;
		exit(1);
	}
	bool hasPrefix=false;
	bool hasFirstFile=false;
	bool hasSecondFile=false;
	std::string prefix;
	std::string delimiter="|"; // default assignment
	std::string firstFile;
	std::string secondFile;

	// get file names and alternate delimiter specifier:
	for(int i=1;i<argc;i++){
    if(argv[i][0]=='-'){
      switch ( argv[i][1] ){
        case 'c':
					delimiter = ",";
					break;
				case 't':
					delimiter = "\t";
					break;
				case 'p':
					delimiter = "|";
					break;
	    }
		}else{
      if(!hasFirstFile){
        firstFile=argv[i];
        hasFirstFile=true;
      }else if(!hasSecondFile){
	      secondFile=argv[i];
				hasSecondFile=true;
			}else{
        prefix=argv[i];
				hasPrefix=true;
			}
	  }
  }

  if(!hasFirstFile || !hasSecondFile){
		std::cerr << "Error: You must specify TWO files to merge together" << std::endl;
		std::cerr << "Usage: umerge [-c|-t|-p] file1 file2 <optional_prefix>" << std::endl;
    std::cerr << "       Optional option is one of the following:" << std::endl;
    std::cerr << "         -c : use a COMMA as the delimiter" << std::endl;
    std::cerr << "         -t : use a TAB   as the delimiter" << std::endl;
    std::cerr << "         -p : use a PIPE  as the delimiter (default)" << std::endl;
		exit(1);

	}

	std::ifstream file1(firstFile);
	std::ifstream file2(secondFile);
	std::string line1;
	std::string line2;
	
	while (std::getline(file1, line1)){
		
		std::getline(file2,line2);
		if(hasPrefix){
			std::cout << prefix << delimiter << line1 << delimiter << line2 << std::endl;
		}else{
			std::cout << line1 << delimiter << line2 << std::endl;
		}
	}
	return 0;
}


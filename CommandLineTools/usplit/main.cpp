#include <sstream>
#include <string>
#include <fstream>
#include <iostream>
#include <iomanip>

int main(int argc, const char *argv[]){
	if(argc<3){
		std::cerr << "usplit is copyright (c) 2026 by Ed Trager and released under GPL 2.0." << std::endl;
		std::cerr << "Usage: usplit <-h> -r <number_of_rows_in_each_resulting_file> <file_name> " << std::endl;
    std::cerr << "       Options are as follows following:" << std::endl;
    std::cerr << "         -h : copy the initial HEADER out to every subsequent file" << std::endl;
		// This option is not going to be implemented in the first draft of this tool:
    //std::cerr << "         -c : specify the COUNT (number) of resulting files" << std::endl;
    std::cerr << "         -r : specify the ROW COUNT in each resulting file" << std::endl;
		std::cerr << "If -r <rows> is not specified, then the tool defaults to 10,000,000 rows per file"<<std::endl;
		exit(1);
	}

	bool writeHeader = false;
	std::string headerRow;
	std::string dataRow;

	int maxRowCount  = 10; // This is the default for when `-r` is not specified

  int maxFileCount = 20;

	std::string inputFileName;
	//std::string outputFileName;

	// get file names and alternate delimiter specifier:
	for(int i=1;i<argc;i++){
    if(argv[i][0]=='-'){
      if(argv[i][1]=='h'){
				writeHeader = true;
			}else if(argv[i][1]=='r'){
				// get next arg as the row count:
        maxRowCount = std::stoi(argv[++i]);
      }
	  }
  }

	// last argument must be file name:
	inputFileName = argv[argc-1];

	std::ifstream inputFile(inputFileName);
	if (!inputFile.is_open()) {
    std::cerr << "Error opening file: " << inputFileName << std::endl;
    exit(1);
  }

	// If the header option, read the header:
	if( writeHeader ){
	  std::getline(inputFile,headerRow);
  }

	for(int fileOrdinal = 1; fileOrdinal <= maxFileCount ; fileOrdinal++){

		// Open and write to a file:
		std::ostringstream outputFileName;
		outputFileName << inputFileName << "_p" << std::setw(3) << std::setfill('0') << fileOrdinal;
	  std::ofstream outputFile(outputFileName.str());
		if (!outputFile.is_open()) {
        std::cerr << "Error opening file: " << outputFileName.str() << std::endl;
        exit(1);
    }
		if(writeHeader){
		  outputFile << headerRow << std::endl;
    }

		// start loop over inputFile:
	  for(int i=0; std::getline(inputFile,dataRow) && i < maxRowCount; i++ ){
		
		  outputFile << dataRow << std::endl;

		}
    // CLOSE OUTPUT FILE:
		outputFile.close();
	}
  // CLOSE INPUT FILE:
	inputFile.close();

	return 0;
}


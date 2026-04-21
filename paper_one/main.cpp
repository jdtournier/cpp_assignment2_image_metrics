#include <iostream>
#include <vector>
#include <fstream>
#include "image.h"








int main(int argc, char* argv[]){
try { 

    if (argc < 2)
      throw std::out_of_range ("expected at least one argument for filename of input file");

std::string infilename= argv[1];
Image img;
img.load_image_data(infilename);


    
   
  }

  catch (std::exception& e) {
     std::cerr << "ERROR: " << e.what() << " - aborting\n";
    return 1;
}






return 0;


}
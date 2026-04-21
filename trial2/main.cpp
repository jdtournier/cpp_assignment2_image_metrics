#include <iostream>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <string>
#include "image.h"
#include "analysis.h"

int main(int argc, char* argv[]){

try{

if (argc<3)
  throw std::runtime_error("Invalid number of inputs");
std::string input_file = argv[1];
std::string output_file = argv[2];
Image img;
img.load_image(input_file);

std::vector<int> histogram=compute_histogram(img);

int threshold = compute_threshold(histogram);

Image mask=compute_mask(img,threshold);
mask.save_image("mask.txt");


Image segmented_image= compute_segmented_image(img,mask);
segmented_image.save_image("seg.txt");
Metrics segmented_image_metrics= compute_metrics(mask,segmented_image);

write_report(threshold,segmented_image_metrics,output_file);




}
catch(const std::exception& e){
   std::cout<<e.what()<<std::endl;
   return 1;
}






return 0;

}















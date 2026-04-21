#include <iostream>
#include <vector>
#include <fstream>
#include <stdexcept>
#include "image.h"






void Image::load_image(const std::string& filename){
   std::ifstream infile(filename);
   if (!infile)
      throw std::runtime_error("Error opening file\n");

   infile>>m_width>>m_height;
   m_pixel_values = std::vector<int>(m_width * m_height, 0);
   for(int row=0;row<m_height;row++){
     for(int col=0; col<m_width;col++)
      infile>>m_pixel_values[row*m_width+col];

   };

};

void Image::save_image(const std::string& filename ){
   std::ofstream outfile(filename);
if(!outfile)
   throw std::runtime_error("Error opening file");
outfile << m_width << " " << m_height << "\n";
for (int row = 0; row< m_height; row++){
    for (int col = 0; col< m_width; col++){
   outfile<<get_pixel(row,col)<<" ";



    }

 outfile << "\n";
}






}
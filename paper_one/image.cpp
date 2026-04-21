#include <iostream>
#include <vector>
#include <fstream>
#include <stdexcept>
#include "image.h"




void Image::load_image_data(const std::string& infilename){
try{
std::ifstream file(infilename);
if (!file)
   throw std::runtime_error("Could not open file: " + infilename);
 file>>m_width>>m_height;
 m_pixel_values.resize(m_height, std::vector<int>(m_width));
 for (int row = 0; row < m_height; ++row) {
    for (int col = 0; col < m_width; ++col) {
        file >> m_pixel_values[row][col];
    }
};
}
catch (const std::exception& e) {
            std::cerr << "ERROR: " << e.what() << "\n";
            throw; // rethrow so main can also handle it if needed
        };








};
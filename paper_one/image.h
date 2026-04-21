# pragma once
#include <iostream>
#include <vector>




class Image{
public:
void load_image_data(const std::string& infilename);
std::vector<int> hisotgram() const{
std::vector<int> histogram(256, 0);  
for (const auto& row : m_pixel_values) {
    for (int val : row) {
        histogram[val]++;
    }
}
    


};

private:

int m_width;
int m_height;
std::vector<std::vector<int>> m_pixel_values;


};
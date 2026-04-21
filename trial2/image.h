# pragma once
#include <iostream>
#include <vector>
#include <string>







class Image
{
public:
Image():m_width(0),m_height(0),m_pixel_values(){};
Image(int width, int height):m_width(width),m_height(height),m_pixel_values(width*height,0){};
void load_image(const std::string& filename);
int height()const{return m_height;};
int width()const{return m_width;};
int get_pixel(int row,int col)const {return m_pixel_values[row*m_width+col];};
void set_pixel(int row, int col, int value){m_pixel_values[row*m_width+col] = value;};
void save_image(const std::string& filename);



private:
int m_width; 
int m_height;
std::vector<int> m_pixel_values;  


};

#pragma once

#include <vector>
#include "image.h"






std::vector<int> compute_histogram(const Image& img);








int compute_threshold(const std::vector<int>& histogram);


Image compute_mask(const Image& img, int threshold);

Image compute_segmented_image(const Image& img,const Image& mask);




struct Metrics{
int area;
float mean;
float variance;

};
   

Metrics compute_metrics(const Image& mask,const Image& segmented_image);

void write_report(int threshold,const Metrics& segmented_image_metrics,const std::string& output_file);
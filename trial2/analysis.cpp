
#include <vector>
#include <fstream>
#include <stdexcept>
#include "image.h"
#include "analysis.h"

std::vector<int> compute_histogram(const Image& img){
  std::vector<int> histogram(256,0);
  for (int row=0;row<img.height();row++){
     for(int col=0;col<img.width();col++){
      int pixel_value=img.get_pixel(row,col);
      histogram[pixel_value]++;
       

     }

  }


return histogram;



}



int compute_threshold(const std::vector<int>& histogram){
    // DEBUG
    int total = 0;
    for(int i = 0; i < 256; i++)
        total += histogram[i];
    std::cout << "Total pixels in histogram: " << total << "\n";
    std::cout << "histogram[100]: " << histogram[100] << "\n";
    std::cout << "histogram[150]: " << histogram[150] << "\n";
    std::cout << "Top histogram values:\n";
for(int i = 0; i < 256; i++){
    if(histogram[i] > 100)
        std::cout << "intensity " << i << ": " << histogram[i] << "\n";
}


int peak_1_index=-1;
int peak_2_index=-1;

for (int i=10;i<246;i++){
bool is_peak=true;
  for(int j=i-10;j<=i+10;j++){
     if(j!=i && histogram[j]>=histogram[i]){
      is_peak=false;
      break;
     }   

  }

if(is_peak){
  if(peak_1_index==-1)
     peak_1_index=i;
  else if (histogram[i]>histogram[peak_1_index]){
     peak_2_index=peak_1_index;
     peak_1_index=i;
  
  }
  else if(peak_2_index==-1||histogram[i]>histogram[peak_2_index])
    peak_2_index=i;
};
};
if(peak_1_index == -1 || peak_2_index == -1){
    std::cerr << "ERROR: could not find two peaks!\n";
    std::cerr << "peak_1: " << peak_1_index << " peak_2: " << peak_2_index << "\n";
    return 0;
}

int left  = std::min(peak_1_index, peak_2_index);
int right = std::max(peak_1_index, peak_2_index);
int threshold = left;

for (int i=left;i<=right;i++){
   if (histogram[i]<histogram[threshold])
      threshold=i;


}
      
return threshold; 
}
 


Image compute_mask(const Image& img, int threshold){
Image mask(img.width(),img.height());
std::vector<int> mask_pixel_values;
for(int row=0;row<img.height();row++){
   for(int col=0;col<img.width();col++){
  int val=img.get_pixel(row,col);
  if(val>threshold)
    mask.set_pixel(row, col, 1);
  else
    mask.set_pixel(row, col, 0);

   }
  }

return mask;


}




Image compute_segmented_image(const Image& img,const Image& mask){
Image seg_img(img.width(),img.height());
for(int row=0;row<img.height();row++){
   for(int col=0;col<img.width();col++){
     int seg_val=img.get_pixel(row,col)*mask.get_pixel(row,col);
     seg_img.set_pixel(row,col,seg_val);



}
}

    return seg_img;



}


Metrics compute_metrics(const Image& mask, const Image& segmented_image){
int area=0;
int sum=0;

for (int row=0;row<mask.height();row++){
   for (int col=0; col<mask.width();col++){
      if(mask.get_pixel(row,col)==1){
        area++;
        sum+=segmented_image.get_pixel(row,col);
      }
     


   }
}
 float mean=(float)sum/area;
 float distance_from_mean=0.0;

for(int row=0;row<segmented_image.height();row++){
   for(int col=0;col<segmented_image.width();col++){
      if (mask.get_pixel(row,col)==1)
         distance_from_mean+=(segmented_image.get_pixel(row,col)-mean)*(segmented_image.get_pixel(row,col)-mean);


       


   }
}

float variance=distance_from_mean/area; 





   

return {area,mean,variance};


}


void write_report(int threshold,const Metrics& segmented_image_metrics,const std::string& output_file){

std::ofstream outfile(output_file);
if(!outfile)
   throw std::runtime_error("Error opening file");

outfile<<"Optimal Threshold Calculated: "<<threshold<<"\n";
outfile<<"Total Cell Area: "<<segmented_image_metrics.area<<"\n";
outfile<<"Mean Intensity: "<<segmented_image_metrics.mean<<"\n";
outfile<<"Variance: "<<segmented_image_metrics.variance<<"\n";

}
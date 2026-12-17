#ifndef CGIMAGE_H
#define CGIMAGE_H

#include <vector>
#include <GLFW/glfw3.h>

#include "EdgeHandling.h"
#include "HoughLine.h"
#include "imgui.h"

class CgImage
{
public:

  CgImage();
  ~CgImage();

public: 
  bool LoadFromFile(const char* filename);
  int getImageWidth();
  int getImageHeight();
  GLuint& getImageTexture();
  // A1
  void setIntensity(int pos_x, int pos_y, int r, int g, int b);
  void setIntensity(int pos_x, int pos_y, int intensity);
  int  getIntensity(int pos_x, int pos_y);

  void drawCross(int r, int g, int b, int linewidth);
  void resetImage();
  void convertImageToGreyScale();

  // A2
  double imageVariance();
  double imageMeanIntensity();
  void histogram(float targetArray[], size_t length);
  void changeContrast(double factor, float targetArray[]);
  void changeBrightness(int value, float targetArray[]);
  void changeBitDepth(int newDepth, float targetArray[256]);
  void robustAutoContrast(float s_low, float s_high, float histogram[256]);

  // A3
  void filterImage(std::vector<int>& coefficients, int kernelWidth, int kernelHeight, int edgeHandling, bool bidirectional = false, bool isDerivativeFilter = false);
  int kernelIndex(int x, int y, int w, int h)
  {
    assert(x<w);
    assert(y<h);
    return y * w + x;
  }
  void gaussianFilterImage(double sigma);

  void resetToOriginal();
  void gaussianFilter(double sigma);

  // A4
  void cannyEdgeDetector(double sigma,  double thresholdLow, double thresholdHigh);
  void usmFilter(double sigma, double a);
  void setCannySigmaDirty() { m_sigma_dirty = true; }
  void setCannyThreshLowDirty() { m_low_threshold_dirty = true; }
  void setCannyThreshHighDirty() { m_high_threshold_dirty = true; }
  void displayCannyEdges();

  // A5
  void houghAccumulatorStraightLine(double cannySigma, double cannyThreshLow, double cannyThreshHigh, int angularSteps, int radialSteps);
  void displayHoughAccumulator();
  void chooseLinesVariantA(int aMin);
  void chooseLinesVariantB(int aMin);
  void recursiveClusterResolution(int i, int j, std::vector<std::tuple<int, int, int>>& cluster);

  void displayHoughLines();
  void displayReducedAccumulatorVariantA(int aMin);
  void displayReducedAccumulatorVariantB(int aMin);
  void printLineParams();

private:
    
  // hold the image data, can be manipulated, call createTexture() after manipulation
  unsigned char* m_image_data;
  unsigned char* m_orig_image_data;

  GLuint m_image_texture;
  int m_image_width; 
  int m_image_height;
  int m_channels;
  int m_orig_channels;

  std::vector<int> m_derivative_filter_results {};

  std::vector<int> m_canny_gradient_magnitudes {};
  std::vector<int> m_canny_max_magnitudes {};
  std::vector<unsigned char> m_canny_binary_edge_pixels {};
  std::vector<int> m_canny_xfiltered {};
  std::vector<int> m_canny_yfiltered {};
  bool m_image_dirty {true}; // set if: new pic loaded
  bool m_sigma_dirty {true};       //
  bool m_low_threshold_dirty {true};
  bool m_high_threshold_dirty {true};

  std::vector<int> m_hough_accumulator_straight_lines {};
  int m_hough_accumulator_width {};
  int m_hough_accumulator_height {};
  std::vector<HoughLine> m_hough_lines {};
  int m_maxAccumulatorValue {};
  double m_a5_d0 {};
  double m_a5_dr {};
  std::vector<std::vector<std::tuple<int, int, int>>> m_post_threshold_clusters {};
  std::vector<unsigned char> m_bresenham_image {};

private:

  // Simple helper function to convert unsigned char* into OpenGL Texture
  void createTexture();

  void storeOriginalImage();
  void deleteImage();
  void deleteOrigImage();
  [[nodiscard]] int pixelIndex(int x, int y) const;
  [[nodiscard]] int pixelIndex(int x, int y, int numberOfChannels) const;
  void swapImageDataToGradientMagnitudes();

  // Aufgabe 3
  void filterImageEdgeHandlingNone(std::vector<int>& coefficients, int kernelWidth, int kernelHeight);
  void filterImageEdgeHandlingZeroPad(std::vector<int>& coefficients, int kernelWidth, int kernelHeight);
  void filterImageEdgeHandlingConstant(std::vector<int>& coefficients, int kernelWidth, int kernelHeight, bool bidirectional, bool isDerivativeFilter = false);
  void filterImageEdgeHandlingMirror(std::vector<int>& coefficients, int kernelWidth, int kernelHeight);

  // Aufgabe 4
  [[nodiscard]] std::vector<int> filterHorizontal(const std::vector<int>& kernel) const;
  [[nodiscard]] std::vector<int> filterVertical(const std::vector<int>& kernel) const;
  [[nodiscard]] int getOrientationSector(double dx, double dy) const;
  [[nodiscard]] bool isLocalMax(std::vector<int>& magnitudes, int col, int row, int direction, double thresholdLow);
  void traceAndTreshold(std::vector<int>& maxMagnitude, std::vector<unsigned char>& binaryEdgePixels, int u0, int v0, double thresholdLow);

  // Aufgabe 5
  bool isLocalMaximum(std::vector<int>& A, int i, int j);
  void bresenhamLines(std::vector<unsigned char>& out, int x1, int y1, int x2, int y2);
  static std::tuple<double, double, int> computeCenterOfMass(std::vector<std::tuple<int, int, int>>& cluster);

};

#endif

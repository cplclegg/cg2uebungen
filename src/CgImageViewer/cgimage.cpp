#define GL_SILENCE_DEPRECATION
#define STB_IMAGE_IMPLEMENTATION

#include "cgimage.h"
#include <GLFW/glfw3.h> 
#include "stb_image.h"
#include <iostream>
#include <algorithm>
#include <complex>
#include <cstring>
#include "HoughLine.h"
#include "EdgeHandling.h"
CgImage::CgImage()
{
    m_image_width=0;
    m_image_height=0;
    m_image_data=nullptr;
    m_orig_image_data=nullptr;
    m_orig_channels=0;
}

CgImage::~CgImage()
{
    delete [] m_image_data;
}

int CgImage::getImageWidth()
{
   return m_image_width;
}

int CgImage::getImageHeight()
{
   return m_image_height;
}

//======================================
//======== Aufgabe 1 ===================
//======================================

void CgImage::setIntensity(int pos_x, int pos_y, int r , int g, int b)
{
    int index = pixelIndex(pos_x, pos_y);
    m_image_data[index] = r;
    m_image_data[index+1] = g;
    m_image_data[index+2] = b;
}

void CgImage::setIntensity(int pos_x, int pos_y, int intensity)
{
    m_image_data[pixelIndex(pos_x, pos_y)] = intensity;
}

int CgImage::getIntensity(int pos_x, int pos_y)
{
    return m_image_data[pixelIndex(pos_x, pos_y)];
}

void CgImage::convertImageToGreyScale()
{

    if (m_channels == 1) return;

    constexpr double rWeight = 0.299;
    constexpr double gWeight = 0.587;
    constexpr double bWeight = 0.114;

    unsigned char* oldDataPointer = m_image_data;
    size_t pixelCount = m_image_width*m_image_height;
    auto greyscale = new unsigned char[pixelCount];
    for (int col = 0; col < m_image_width; ++col)
    {
        for (int row = 0; row < m_image_height; ++row)
        {
            int rgbIndex = pixelIndex(col, row);
            int weightedIntensity = (int)((double)m_image_data[rgbIndex]*rWeight);
            weightedIntensity += (int)((double)m_image_data[rgbIndex+1]*gWeight);
            weightedIntensity += (int)((double)m_image_data[rgbIndex+2]*bWeight);
            greyscale[pixelIndex(col, row, 1)] = weightedIntensity;
        }
    }
    m_image_data = greyscale;
    m_channels = 1;
    stbi_image_free(oldDataPointer);
    createTexture();
}

void CgImage::drawCross(int r, int g, int b, int linewidth)
{
    storeOriginalImage();

    // calculate start and end w/h to center cross with correct width
    int verticalStartColumn  {(m_image_width - linewidth) / 2};
    int verticalEndColumn {verticalStartColumn + linewidth};
    int horizontalStartRow {(m_image_height - linewidth) / 2};
    int horizontalEndRow {horizontalStartRow + linewidth};

    // iterate horizontal line by line
    for (int h_row = horizontalStartRow; h_row < horizontalEndRow; ++h_row)
    {
        for (int h_col = 0; h_col < m_image_width; ++h_col)
        {
            if (m_channels == 3)
                setIntensity(h_col, h_row, r, g, b);
            else
                setIntensity(h_col, h_row, r);
        }
    }

    // iterate vertical column by column
    for (int v_row = 0; v_row < m_image_height; ++v_row)
    {
        for (int v_col = verticalStartColumn; v_col < verticalEndColumn; ++v_col)
        {
            if (m_channels == 3)
                setIntensity(v_col, v_row, r, g, b);
            else
                setIntensity(v_col, v_row, r);
        }
    }

    // create texture from the processed image data for opengl to render
    createTexture();

    resetImage();
}

void CgImage::storeOriginalImage()
{
    // eine Kopie des aktuellen Bildes merken
    int pixelCount = m_image_width*m_image_height;
    size_t imageMemSize = pixelCount * m_channels * sizeof(unsigned char);
    m_orig_image_data = new unsigned char[imageMemSize];
    memcpy(m_orig_image_data, m_image_data, imageMemSize);
    m_orig_channels = m_channels;
}

void CgImage::resetImage()
{
    // aktuelles Bild aus der Kopie wiederherstellen ohne neu zu laden
    int pixelCount = m_image_width*m_image_height;
    size_t imageMemSize = pixelCount * m_channels * sizeof(unsigned char);
    memcpy(m_image_data, m_orig_image_data, imageMemSize);
}

void CgImage::deleteImage()
{
    // Speicher aufräumen, wird z.B. aufgerufen wenn ein neues Bild geladen wird
    stbi_image_free(m_image_data);
    m_image_data = nullptr;
}
void CgImage::deleteOrigImage()
{
    // Speicher aufräumen, wird z.B. aufgerufen bevor ein aktuelles Bild gemerkt werden soll
    free(m_orig_image_data);
    m_orig_image_data = nullptr;
}

int CgImage::pixelIndex(const int x, const int y) const
{
    if (!(x < m_image_width && y < m_image_height))
    {
        std::cout << "Error: out of bounds matrix access. (x,y)=(" << x << "," << y << ")\n";
    }
    assert(x < m_image_width && y < m_image_height);
    return y*m_channels*m_image_width + m_channels*x;
}

int CgImage::pixelIndex(const int x, const int y, const int numberOfChannels) const
{
    assert(x < m_image_width && y < m_image_height);
    return y*numberOfChannels*m_image_width + numberOfChannels*x;
}

//======================================
//======== Aufgabe 2 ===================
//======================================

double CgImage::imageVariance()
{
    double meanIntensity {imageMeanIntensity()};
    double pixelCount = {(double)(m_image_width*m_image_height)};
    double accumulator {0};
    for (int i = 0; i < pixelCount; ++i)
    {
        double diffFromMean {((double)m_image_data[i]-meanIntensity)};
        accumulator += diffFromMean*diffFromMean;
    }
    return accumulator/pixelCount;
}

double CgImage::imageMeanIntensity()
{
    //convertImageToGreyScale();
    double pixelCount {(double)(m_image_width*m_image_height)};
    double accumulator {0};
    for (int i = 0; i < m_image_width; ++i)
    {
        accumulator += m_image_data[i];
    }
    return accumulator/pixelCount;
}

void CgImage::histogram(float targetArray[256], size_t length)
{
    for (int k = 0; k < 256; ++k)
    {
        targetArray[k] = 0.0;
    }
    int pixelCount {m_image_width*m_image_height};
    for (int i = 0; i < pixelCount; ++i)
    {
        targetArray[m_image_data[i]]++;
    }
    /* debug print
    float total = 0.0f;
    for (int j = 0; j < length; ++j)
    {
        total += targetArray[j];
        std::cout << j << ": " << targetArray[j] << " ";
        std::cout << std::endl;
    }
    std::cout << "Total: " << total << std::endl;
    */
}

void CgImage::changeContrast(double factor, float targetArray[256])
{
    //convertImageToGreyScale();
    storeOriginalImage();
    int pixelCount {m_image_width*m_image_height};
    for (int i = 0; i < pixelCount; ++i)
    {
        int newVal {(int)((double)m_image_data[i] * factor)};
        if (newVal > 255) newVal = 255;
        m_image_data[i] = newVal;
    }
    createTexture();
    histogram(targetArray, 256);
    resetImage();
}

void CgImage::changeBrightness(int value, float targetArray[256])
{
    //convertImageToGreyScale();
    storeOriginalImage();
    int pixelCount {m_image_width*m_image_height};
    for (int i = 0; i < pixelCount; ++i)
    {
        int newVal {m_image_data[i]+value};
        if (newVal > 255)
        {
            newVal = 255;
            m_image_data[i] = newVal;
            continue;
        }
        if (newVal < 0) newVal = 0;
        m_image_data[i] = newVal;
    }
    createTexture();
    histogram(targetArray, 256);
    resetImage();
}

void CgImage::changeBitDepth(int newDepth, float targetArray[256])
{
    //convertImageToGreyScale();
    storeOriginalImage();

    int pixelCount {m_image_width*m_image_height};
    for (int i = 0; i < pixelCount; ++i)
    {
        unsigned int newMaxVal = (1 << newDepth)-1; // bit shift left by n == mult by 2^n
        unsigned int quantizedPixel = (m_image_data[i] * newMaxVal+127)/255; // ratio of old val to old max val applied to new max val
                                                                             // with offset applied for correct rounding
        unsigned char result = (quantizedPixel*255)/newMaxVal; // ratio of new val to new max val applied to old max val
        m_image_data[i] = result;
    }

    createTexture();
    histogram(targetArray, 256);
    resetImage();
}

void CgImage::robustAutoContrast(float s_low, float s_high, float histogramArray[256])
{
    float accumulatedHistogram[256];
    histogram(histogramArray, 256);
    accumulatedHistogram[0] = histogramArray[0];

    int pixelCount {m_image_width*m_image_height};
    int lowDiscardAmount {(int)(s_low * (float)pixelCount)};
    int highDiscardAmount {(int)((float)pixelCount * (1.0f-s_high))};
    int atick_low {0};
    int atick_high {0};
    int a_min {0};
    int a_max {255};
    for (int l = 1; l < 256; ++l)
    {
        accumulatedHistogram[l] = histogramArray[l] + accumulatedHistogram[l-1];
    }

    for (int i = 0; i < 256; ++i)
    {
        if (accumulatedHistogram[i] >= lowDiscardAmount)
        {
            atick_low = i;
            break;
        }
    }

    for (int j = 255; j >= 0; --j)
    {
        if (accumulatedHistogram[j] <= highDiscardAmount)
        {
            atick_high = j;
            break;
        }
    }
    int atick_diff {atick_high-atick_low};
    int a_range = a_max-a_min;
    storeOriginalImage();
    for (int k = 0; k < pixelCount; ++k)
    {
        int pixelIntensity = m_image_data[k];
        if (pixelIntensity <= atick_low)
        {
            m_image_data[k] = a_min;
            continue;
        }
        if (pixelIntensity > atick_low && pixelIntensity < atick_high)
        {
            m_image_data[k] = a_min + (pixelIntensity - atick_low)*(a_range/atick_diff);
            continue;
        }
        if (pixelIntensity >= atick_high)
        {
            m_image_data[k] = a_max;
        }
    }
    createTexture();
    histogram(histogramArray, 256);
    resetImage();
}

//==================================================================================
//=================================== Aufgabe 3 ====================================
//==================================================================================

void CgImage::filterImage(std::vector<int>& coefficients, int kernelWidth, int kernelHeight, int edgeHandling, bool bidirectional, bool isDerivativeFilter)
{
    switch (edgeHandling)
    {
    case EDGE_HANDLING_NONE:
        storeOriginalImage();
        filterImageEdgeHandlingNone(coefficients, kernelWidth, kernelHeight);
        createTexture();
        resetImage();
        break;
    case EDGE_HANDLING_ZERO_PAD:
        storeOriginalImage();
        filterImageEdgeHandlingZeroPad(coefficients, kernelWidth, kernelHeight);
        createTexture();
        resetImage();
        break;
    case EDGE_HANDLING_CONSTANT:
        storeOriginalImage();
        filterImageEdgeHandlingConstant(coefficients, kernelWidth, kernelHeight, bidirectional, isDerivativeFilter);
        createTexture();
        resetImage();
        break;
    case EDGE_HANDLING_MIRROR:
        storeOriginalImage();
        filterImageEdgeHandlingMirror(coefficients, kernelWidth, kernelHeight);
        createTexture();
        resetImage();
        break;
    default:
        break;
    }
}

void CgImage::filterImageEdgeHandlingNone(std::vector<int>& coefficients, int kernelWidth, int kernelHeight)
{
    std::cout << "Edge handling: none\n";
    // M = rows, N = columns // K = kernel row side length, L = kernel column side length
    //convertImageToGreyScale();
    int K = kernelWidth / 2;
    int L = kernelHeight / 2;
    int sumOfCoefficients {0};
    size_t numberOfCoefficients = coefficients.size();
    for (size_t i = 0; i < numberOfCoefficients; ++i)
    {
        sumOfCoefficients += coefficients.at(i);
    }
    auto weightingFactor = 1.0/static_cast<double>(sumOfCoefficients);

    // set up output image

    size_t imageSize = m_image_height*m_image_width;
    auto outputImage = new unsigned char[imageSize];
    for (int imageCol = 0; imageCol < m_image_width; ++imageCol)
    {
        for (int imageRow = 0; imageRow < m_image_height; ++imageRow)
        {
            bool pixelOutOfBounds = (imageCol < K || imageCol >= m_image_width-K) || (imageRow < L || imageRow >= m_image_height - L);
            //std::cout << "Pixel (col: " << imageCol << ", row: " << imageRow << ")" << " Out of bounds: " << pixelOutOfBounds << " L: " << L << " K: " << K << " Pixel Value: " << (int)m_image_data[pixelIndex(imageCol, imageRow)] << std::endl;
            if (!pixelOutOfBounds)
            {
                // for each pixel:
                // calculate min col index: (col - K)
                // calculate min row index: (row - L)
                // iterate over kernel col by row in nested loop
                int accumulator {0};
                for (int kernelCol = 0; kernelCol < kernelWidth; ++kernelCol)
                {
                    for (int kernelRow = 0; kernelRow < kernelHeight; ++kernelRow)
                    {
                        accumulator += m_image_data[pixelIndex(imageCol+kernelCol-K, imageRow+kernelRow-L)]
                                       * coefficients.at(kernelIndex(kernelCol, kernelRow, kernelWidth, kernelHeight));
                    }
                }
                //std::cout << " Accumulator value: " << accumulator;
                outputImage[pixelIndex(imageCol, imageRow)] = (unsigned char)(std::clamp((int)((double)accumulator*weightingFactor), 0, 255));
                //std::cout << ". weighting factor: " << weightingFactor << ". New Pixel Value: " << (int)(outputImage[pixelIndex(imageCol, imageRow)]) << std::endl;
            } else
            {
                outputImage[pixelIndex(imageCol, imageRow)] = m_image_data[pixelIndex(imageCol, imageRow)];
                //std::cout << " New = Old = " << (int)outputImage[pixelIndex(imageCol, imageRow)] << std::endl;
            }
        }

    }
    auto old_image_data = m_image_data;
    m_image_data = outputImage;
    free(old_image_data);
}

void CgImage::filterImageEdgeHandlingZeroPad(std::vector<int>& coefficients, int kernelWidth, int kernelHeight)
{
    std::cout << "Edge handling: zero pad\n";
    // M = rows, N = columns // K = kernel row side length, L = kernel column side length
    int K = kernelWidth / 2;
    int L = kernelHeight / 2;
    int sumOfCoefficients {0};
    size_t numberOfCoefficients = coefficients.size();
    for (size_t i = 0; i < numberOfCoefficients; ++i)
    {
        sumOfCoefficients += coefficients.at(i);
    }
    auto weightingFactor = 1.0/static_cast<double>(sumOfCoefficients);

    // set up output image

    size_t imageSize = m_image_height*m_image_width;
    auto outputImage = new unsigned char[imageSize];
    for (int imageCol = 0; imageCol < m_image_width; ++imageCol)
    {
        for (int imageRow = 0; imageRow < m_image_height; ++imageRow)
        {
            //std::cout << "Pixel (col: " << imageCol << ", row: " << imageRow << ")" << " Out of bounds: " << pixelOutOfBounds << " L: " << L << " K: " << K << " Pixel Value: " << (int)m_image_data[pixelIndex(imageCol, imageRow)] << std::endl;
            // for each pixel:
            // calculate min col index: (col - K)
            // calculate min row index: (row - L)
            // iterate over kernel col by row in nested loop
            int accumulator {0};
            for (int kernelCol = 0; kernelCol < kernelWidth; ++kernelCol)
            {
                for (int kernelRow = 0; kernelRow < kernelHeight; ++kernelRow)
                {
                    int edgeHandlingX = imageCol+kernelCol-K;
                    int edgeHandlingY = imageRow+kernelRow-L;
                    if (!(edgeHandlingX < 0 || edgeHandlingY < 0 || edgeHandlingX >= m_image_width || edgeHandlingY >= m_image_height))
                    {
                        accumulator += m_image_data[pixelIndex(edgeHandlingX, edgeHandlingY)]
                                      * coefficients.at(kernelIndex(kernelCol, kernelRow, kernelWidth, kernelHeight));
                    }
                }
            }
            //std::cout << " Accumulator value: " << accumulator;
            outputImage[pixelIndex(imageCol, imageRow)] = (unsigned char)(std::clamp((int)((double)accumulator*weightingFactor), 0, 255));
            //std::cout << ". weighting factor: " << weightingFactor << ". New Pixel Value: " << (int)(outputImage[pixelIndex(imageCol, imageRow)]) << std::endl;
        }

    }
    auto old_image_data = m_image_data;
    m_image_data = outputImage;
    free(old_image_data);
}

void CgImage::filterImageEdgeHandlingMirror(std::vector<int>& coefficients, int kernelWidth, int kernelHeight)
{
    std::cout << "Edge handling: mirror\n";
    // M = rows, N = columns // K = kernel row side length, L = kernel column side length
    int K = kernelWidth / 2;
    int L = kernelHeight / 2;
    int sumOfCoefficients {0};
    size_t numberOfCoefficients = coefficients.size();
    for (size_t i = 0; i < numberOfCoefficients; ++i)
    {
        sumOfCoefficients += coefficients.at(i);
    }
    auto weightingFactor = 1.0/static_cast<double>(sumOfCoefficients);

    // set up output image

    size_t imageSize = m_image_height*m_image_width;
    auto outputImage = new unsigned char[imageSize];
    // iterate over image
    for (int imageCol = 0; imageCol < m_image_width; ++imageCol)
    {
        for (int imageRow = 0; imageRow < m_image_height; ++imageRow)
        {
            // iterate over kernel col by row in nested loop
            int accumulator {0};
            for (int kernelCol = 0; kernelCol < kernelWidth; ++kernelCol)
            {
                for (int kernelRow = 0; kernelRow < kernelHeight; ++kernelRow)
                {
                    int edgeHandlingX {};
                    int edgeHandlingY {};

                    edgeHandlingX = std::abs(imageCol+kernelCol-K);
                    edgeHandlingY = std::abs(imageRow+kernelRow-L);

                    if (edgeHandlingX >= m_image_width)
                    {
                        int overshoot = edgeHandlingX - (m_image_width-1);
                        edgeHandlingX = m_image_width - 1 - overshoot;
                    }
                    if (edgeHandlingY >= m_image_height)
                    {
                        int overshoot = edgeHandlingY - (m_image_height-1);
                        edgeHandlingY = m_image_height - 1 - overshoot;
                    }

                    accumulator += m_image_data[pixelIndex(edgeHandlingX, edgeHandlingY)]
                                   * coefficients.at(kernelIndex(kernelCol, kernelRow, kernelWidth, kernelHeight));
                }
            }
            outputImage[pixelIndex(imageCol, imageRow)] = (unsigned char)(std::clamp((int)((double)accumulator*weightingFactor), 0, 255));
        }

    }
    auto old_image_data = m_image_data;
    m_image_data = outputImage;
    free(old_image_data);
}

void CgImage::filterImageEdgeHandlingConstant(std::vector<int>& coefficients, int kernelWidth, int kernelHeight, bool bidirectional, bool isDerivativeFilter)
{
    std::cout << "Edge handling: constant\n";
    // M = rows, N = columns // K = kernel row side length, L = kernel column side length
    int K = kernelWidth / 2;
    int L = kernelHeight / 2;
    int sumOfCoefficients {0};
    size_t numberOfCoefficients = coefficients.size();
    for (size_t i = 0; i < numberOfCoefficients; ++i)
    {
        sumOfCoefficients += std::abs(coefficients.at(i));
    }
    double weightingFactor {};
    if (sumOfCoefficients != 0) weightingFactor = 1.0/static_cast<double>(sumOfCoefficients);

    // set up output

    size_t imageSize = m_image_height*m_image_width;
    unsigned char* outputImage {};
    std::vector<int> transposedKernelPassDerivativeResult;
    if (isDerivativeFilter)
    {
        m_derivative_filter_results.resize(imageSize);
        if (bidirectional) transposedKernelPassDerivativeResult.resize(imageSize);
    }
    else outputImage = new unsigned char[imageSize];
    for (int imageCol = 0; imageCol < m_image_width; ++imageCol)
    {
        for (int imageRow = 0; imageRow < m_image_height; ++imageRow)
        {
            //std::cout << "Pixel (col: " << imageCol << ", row: " << imageRow << ")" << " Out of bounds: " << pixelOutOfBounds << " L: " << L << " K: " << K << " Pixel Value: " << (int)m_image_data[pixelIndex(imageCol, imageRow)] << std::endl;
            // for each pixel:
            // calculate min col index: (col - K)
            // calculate min row index: (row - L)
            // iterate over kernel col by row in nested loop
            int accumulator {0};
            int transposedKernelAccumulator {0};
            for (int kernelCol = 0; kernelCol < kernelWidth; ++kernelCol)
            {
                for (int kernelRow = 0; kernelRow < kernelHeight; ++kernelRow)
                {
                    int edgeHandlingX = std::clamp(imageCol+kernelCol-K, 0, m_image_width-1);
                    int edgeHandlingY = std::clamp(imageRow+kernelRow-L, 0, m_image_height-1);
                    accumulator += m_image_data[pixelIndex(edgeHandlingX, edgeHandlingY)]
                                   * coefficients.at(kernelIndex(kernelCol, kernelRow, kernelWidth, kernelHeight));
                    if (bidirectional)
                    {
                        transposedKernelAccumulator += m_image_data[pixelIndex(edgeHandlingX, edgeHandlingY)]
                                       * coefficients.at(kernelIndex(kernelRow, kernelCol, kernelWidth, kernelHeight));
                    }
                }
            }
            //std::cout << " Accumulator value: " << accumulator;
            if (isDerivativeFilter)
            {
                m_derivative_filter_results[pixelIndex(imageCol, imageRow)] = (int)std::clamp(accumulator*weightingFactor, -127.0, 128.0);
                if (bidirectional)transposedKernelPassDerivativeResult[pixelIndex(imageCol, imageRow)] = transposedKernelAccumulator;
            }
            else outputImage[pixelIndex(imageCol, imageRow)] = (unsigned char)std::clamp(accumulator*weightingFactor, 0.0, 255.0);
            //std::cout << ". weighting factor: " << weightingFactor << ". New Pixel Value: " << (int)(outputImage[pixelIndex(imageCol, imageRow)]) << std::endl;
        }
    }
    if (bidirectional)
    {
        for (int i = 0; i < imageSize; ++i)
        {
            int a = m_derivative_filter_results[i];
            int b = transposedKernelPassDerivativeResult[i];
            m_derivative_filter_results[i] = (int)std::sqrt(a*a + b*b);
        }
    }
    if (isDerivativeFilter) swapImageDataToGradientMagnitudes();
    else
    {
        auto old_image_data = m_image_data;
        m_image_data = outputImage;
        free(old_image_data);
    }
}

void CgImage::swapImageDataToGradientMagnitudes()
{
    for (int i = 0; i < m_derivative_filter_results.size(); ++i)
    {
        m_image_data[i] = (unsigned char)std::clamp(m_derivative_filter_results[i]+127, 0, 255);
    }
}

void CgImage::gaussianFilterImage(double sigma)
{
    storeOriginalImage();
    gaussianFilter(sigma);
    createTexture();
    resetImage();
}

void CgImage::gaussianFilter(double sigma)
{
    int center =  static_cast<int>(std::ceil(3.0*sigma));
    const size_t kernelSize1D = 2*center+1;
    std::vector<double> kernel {};
    kernel.resize(kernelSize1D);
    double sigmaSquared = sigma*sigma;
    double sum {};
    for (int i = 0; i < kernel.size(); ++i)
    {
        double r = center - i;
        kernel.at(i) = std::exp(-0.5*(r*r)/sigmaSquared);
        sum += kernel.at(i);
    }
    for (auto& coefficient : kernel)
    {
        coefficient /= sum;
    }
    int halfKernelSize = static_cast<int>(kernelSize1D) / 2;

    int imageSize = m_image_width*m_image_height;
    std::vector<double> intermediateImage (imageSize);
    std::cout << "rowpass\n";
    for (int rowRowPass = 0; rowRowPass < m_image_height; ++rowRowPass)
    {
        for (int colRowPass = 0; colRowPass < m_image_width; ++colRowPass)
        {
            double accumulator {0.0};
            for (int kernelIndex = 0; kernelIndex < kernel.size(); ++kernelIndex)
            {
                int imageIndexX = std::clamp(colRowPass + kernelIndex - halfKernelSize, 0, m_image_width-1);
                accumulator += static_cast<double>(m_image_data[pixelIndex(imageIndexX, rowRowPass)]) * kernel.at(kernelIndex);
            }
            intermediateImage[pixelIndex(colRowPass, rowRowPass)] = accumulator;
        }
    }
    std::cout << "colpass\n";

    // columns, result stored back in m_image_data
    for (int rowColPass = 0; rowColPass < m_image_height; ++rowColPass)
    {
        for (int colColPass = 0; colColPass < m_image_width; ++colColPass)
        {
            double accumulator {0.0f};
            for (int kernelIndex = 0; kernelIndex < kernel.size(); ++kernelIndex)
            {
                int imageIndexY = std::clamp(rowColPass + kernelIndex - halfKernelSize, 0, m_image_height-1);
                accumulator += intermediateImage[pixelIndex(colColPass, imageIndexY)] * kernel.at(kernelIndex);
            }
            m_image_data[pixelIndex(colColPass, rowColPass)] = static_cast<unsigned char>(std::clamp(accumulator, 0.0, 255.0));
        }
    }
}

void CgImage::resetToOriginal()
{
    resetImage();
    createTexture();
}


//==================================================================================
//=================================== Aufgabe 4 ====================================
//==================================================================================

void CgImage::cannyEdgeDetector(double sigma,  double thresholdLow, double thresholdHigh)
{
    std::cout << "Canny edge detection\n";
    if (!(m_image_dirty || m_sigma_dirty || m_low_threshold_dirty || m_high_threshold_dirty))
    {
        std::cout << "Nothing to do.\n";
        return;
    };
    // everything depend on sigma.
    bool magnitudesDirty {false};
    bool maxMagnitudeDirty {false};
    auto pixelCount = m_image_width*m_image_height;

    if (m_image_dirty || m_sigma_dirty)
    {
        storeOriginalImage();
        gaussianFilter(sigma);
        std::vector gradientKernel {-1, 0, 1};
        m_canny_xfiltered = filterHorizontal(gradientKernel);
        m_canny_yfiltered = filterVertical(gradientKernel);
        m_canny_gradient_magnitudes.resize(pixelCount);
        m_canny_binary_edge_pixels.assign(pixelCount, 0);
        std::cout << "prep done\n";
        for (int col = 0; col < m_image_width; ++col)
        {
            for (int row = 0; row < m_image_height; ++row)
            {
                double xGradSquared = m_canny_xfiltered[pixelIndex(col, row)] * m_canny_xfiltered[pixelIndex(col, row)];
                double yGradSquared = m_canny_yfiltered[pixelIndex(col, row)] * m_canny_yfiltered[pixelIndex(col, row)];
                m_canny_gradient_magnitudes[pixelIndex(col, row)] = std::sqrt(xGradSquared+yGradSquared);
                //std::cout << "Gradient magnitude at uv(" << col << "," << row << "): " << gradientMagnitudes[pixelIndex(col, row)] << std::endl;;
            }
        }
        magnitudesDirty = true;
        std::cout << "magnitudes done\n";
    }
    if (m_low_threshold_dirty || magnitudesDirty)
    {

        std::cout << "Threshold low changed: " << m_low_threshold_dirty << " or magnitude recomputed: " << magnitudesDirty << std::endl;
        m_canny_max_magnitudes.assign(pixelCount, 0.0);
        for (int u = 1; u < m_image_width-1; ++u)
        {
            for (int v = 1; v < m_image_height-1; ++v)
            {
                auto dx = m_canny_xfiltered.at(pixelIndex(u, v));
                auto dy = m_canny_yfiltered.at(pixelIndex(u, v));
                int orientationSector = getOrientationSector(dx, dy);
                auto mag = m_canny_gradient_magnitudes.at(pixelIndex(u,v));
                if (isLocalMax(m_canny_gradient_magnitudes, u, v, orientationSector, thresholdLow))
                {
                    m_canny_max_magnitudes.at(pixelIndex(u,v)) = mag;
                }
            }
        }
        maxMagnitudeDirty = true;
        std::cout << "local maxima\n";
    }
    if (maxMagnitudeDirty || m_high_threshold_dirty || m_low_threshold_dirty)
    {
        std::cout << "Regenerating binary edge pixels.\nThreshold low changed: " << m_low_threshold_dirty << " or threshold high changed: " << m_high_threshold_dirty
        << " or max magnitude recomputed: " << maxMagnitudeDirty << std::endl;;
        m_canny_binary_edge_pixels.assign(pixelCount, 0);
        for (int u = 1; u < m_image_width-1; ++u)
        {
            for (int v = 1; v < m_image_height-1; ++v)
            {
                if (m_canny_max_magnitudes.at(pixelIndex(u,v)) >= thresholdHigh && m_canny_binary_edge_pixels.at(pixelIndex(u,v)) == 0)
                {
                    traceAndTreshold(m_canny_max_magnitudes, m_canny_binary_edge_pixels, u, v, thresholdLow);
                }
            }
        }
        std::cout << "end of recursion\n";
        m_image_dirty = false;
        m_sigma_dirty = false;
        m_low_threshold_dirty = false;
        m_high_threshold_dirty = false;
        std::cout<<"flags reset\n";
    }
}

void CgImage::displayCannyEdges()
{
    auto oldImageData = m_image_data;
    m_image_data = m_canny_binary_edge_pixels.data();
    createTexture();
    std::cout << "createTexture called\n";
    m_image_data = oldImageData;
    std::cout<<"pointer reset\n";
    resetImage();
    std::cout << "image reset.\n";
}

int CgImage::getOrientationSector(double dx, double dy) const
{
    constexpr double piEigths = 3.14159265359/8;
    double dx_tick = std::cos(piEigths)*dx + -std::sin(piEigths)*dy;
    double dy_tick = std::sin(piEigths)*dx + std::cos(piEigths)*dy;
    if (dy_tick < 0)
    {
        dx_tick *= -1;
        dy_tick *= -1;
    }
    if (dx_tick >= 0 && dx_tick >= dy_tick) return 0;
    if (dx_tick >= 0 && dx_tick < dy_tick) return 1;
    if (dx_tick < 0 && -dx_tick < dy_tick) return 2;
    if (dx_tick < 0 && -dx_tick >= dy_tick) return 3;
    std::cout << "sector computation failed\n";
    return -1;
}

bool CgImage::isLocalMax(std::vector<int>& magnitudes, int col, int row, int direction, double thresholdLow)
{
    int mC = magnitudes.at(pixelIndex(col, row));
    if (mC < thresholdLow) return false;
    int mL {}, mR {};
    switch (direction)
    {
    case 0:
        mL = magnitudes.at(pixelIndex(col-1, row));
        mR = magnitudes.at(pixelIndex(col+1, row));
        break;
    case 1:
        mL = magnitudes.at(pixelIndex(col-1, row-1));
        mR = magnitudes.at(pixelIndex(col+1, row+1));
        break;
    case 2:
        mL = magnitudes.at(pixelIndex(col, row-1));
        mR = magnitudes.at(pixelIndex(col, row+1));
        break;
    case 3:
        mL = magnitudes.at(pixelIndex(col-1, row+1));
        mR = magnitudes.at(pixelIndex(col+1, row-1));
        break;
    default:
        break;
    }
    return (mL <= mC) && (mC >= mR);
}

void CgImage::traceAndTreshold(std::vector<int>& maxMagnitude, std::vector<unsigned char>& binaryEdgePixels, int u0, int v0, double thresholdLow)
{
    binaryEdgePixels.at(pixelIndex(u0, v0)) = 255;
    int uL = std::max(u0-1, 0);
    int uR = std::min(u0+1, m_image_width-1);
    int vT = std::max(v0-1, 0);
    int vB = std::min(v0+1, m_image_height-1);

    for (int u = uL; u <= uR; ++u)
    {
        for (int v = vT; v <= vB; ++v)
        {
            if (maxMagnitude.at(pixelIndex(u, v)) >= thresholdLow && binaryEdgePixels.at(pixelIndex(u,v)) == 0)
            {
                traceAndTreshold(maxMagnitude, binaryEdgePixels, u, v, thresholdLow);
            }
        }
    }
}

void CgImage::usmFilter(double sigma, double a)
{
    storeOriginalImage();
    gaussianFilter(sigma);
    int imageSize = m_image_width*m_image_height;
    auto filteredImageData = new unsigned char[imageSize];
    std::memcpy(filteredImageData, m_image_data, imageSize);
    resetImage();
    std::vector<int> mask (imageSize);
    for (int i = 0; i < imageSize; ++i)
    {
        //std::cout << "Filtered image value: " << (int)filteredImageData[i] << ". Original: " << (int)m_image_data[i];
        mask[i] = (int)m_image_data[i]-(int)filteredImageData[i];
        //std::cout << ". Mask value: " << mask[i];
        mask[i] = (int)((double)mask[i] * a);
        //std::cout << ". Weighted mask value: " << mask[i];
        m_image_data[i] = std::clamp(m_image_data[i]+mask[i], 0, 255);
        //std::cout << ". Clamped image value: " << (int)m_image_data[i] << std::endl;
    }
    createTexture();
    resetImage();
}

//==================================================================================
//=============================== Aufgabe 4 helpers ================================
//==================================================================================

std::vector<int> CgImage::filterHorizontal(const std::vector<int>& kernel) const
{
    size_t radius = kernel.size()/2;
    int coefficientSum {0};
    for (auto& x : kernel)
    {
        coefficientSum += std::abs(x);
    }

    std::vector<int> result(m_image_width*m_image_height);
    for (int row = 0; row < m_image_height; ++row)
    {
        for (int col = 0; col < m_image_width; ++col)
        {
            int accumulator {0};
            for (int kernelIndex = 0; kernelIndex < kernel.size(); ++kernelIndex)
            {
                int imageX = std::clamp(static_cast<int>(col - radius + kernelIndex), 0, m_image_width-1);
                int imageY = row;
                accumulator += m_image_data[pixelIndex(imageX, imageY)]*kernel.at(kernelIndex);
            }
            result.at(pixelIndex(col, row)) = accumulator;
        }
    }
    return result;
}

std::vector<int> CgImage::filterVertical(const std::vector<int>& kernel) const
{
    size_t radius = kernel.size()/2;
    int coefficientSum {0};
    for (auto& x : kernel)
    {
        coefficientSum += std::abs(x);
    }
    std::vector<int> result(m_image_width*m_image_height);
    for (int row = 0; row < m_image_height; ++row)
    {
        for (int col = 0; col < m_image_width; ++col)
        {
            int accumulator {0};
            for (int kernelIndex = 0; kernelIndex < kernel.size(); ++kernelIndex)
            {
                int imageX = col;
                int imageY = std::clamp(static_cast<int>(row - radius + kernelIndex), 0, m_image_height-1);
                accumulator += m_image_data[pixelIndex(imageX, imageY)]*kernel.at(kernelIndex);
            }
            result.at(pixelIndex(col, row)) = accumulator;
        }
    }
    return result;
}

//==================================================================================
//=================================== Aufgabe 5 ====================================
//==================================================================================

void CgImage::houghAccumulatorStraightLine(double cannySigma, double cannyThreshLow, double cannyThreshHigh, int angularSteps, int radialSteps)
{
    storeOriginalImage();
    // prepare canny binary edge pixels
    cannyEdgeDetector(cannySigma, cannyThreshLow, cannyThreshHigh);
    // setup
    constexpr double pi = 3.141592653589793;
    int& M = m_image_width;
    int& N = m_image_height;
    int& m = angularSteps;
    m_hough_accumulator_width = m;
    int& n = radialSteps;
    m_hough_accumulator_height = n;
    std::vector<unsigned char>& I = m_canny_binary_edge_pixels;
    int xr = M/2;
    int yr = N/2;
    double d0 = pi/m;
    double dr = std::sqrt(M*M + N*N)/n;
    int j0 = n/2;
    // variables for inside loop scope
    double theta {};
    double r {};
    // create map A
    int accumulatorSize = m_hough_accumulator_width*m_hough_accumulator_height;
    m_hough_accumulator_straight_lines.assign(accumulatorSize, 0);
    // accumulate
    int maxAccumulatorValue {0};
    std::cout << "Filling accumulator\n";
    for (int u = 0; u < M; ++u)
    {
        for (int v = 0; v < N; ++v)
        {
            if (I.at(pixelIndex(u,v)) > 0)
            {
                int x = u-xr;
                int y = v-yr;
                for (int i = 0; i < m_hough_accumulator_width; ++i)
                {
                    theta = d0 * i;
                    r = x*std::cos(theta) + y*std::sin(theta);
                    int j = j0 +(int)std::round(r/dr);
                    int temp = ++m_hough_accumulator_straight_lines.at(kernelIndex(i,j,m_hough_accumulator_width,m_hough_accumulator_height));
                    maxAccumulatorValue = std::max(temp, maxAccumulatorValue);
                }
            }
        }
    }
    m_maxAccumulatorValue = maxAccumulatorValue;
    m_a5_d0 = d0;
    m_a5_dr = dr;
    resetImage();
}

void CgImage::chooseLinesVariantA(int aMin)
{
    auto backup = m_hough_accumulator_straight_lines;
    m_hough_lines.clear();
    m_post_threshold_clusters.clear();
    double maxDiscardValue = m_maxAccumulatorValue * (aMin/100.0);
    int accumulatorSize = m_hough_accumulator_width*m_hough_accumulator_height;
    // discard all accumulator values below threshold
    for (int i = 0; i < accumulatorSize; ++i)
    {
        int& value = m_hough_accumulator_straight_lines.at(i);
        if (value <= maxDiscardValue) value = 0;
    }
    for(int i = 0; i < m_hough_accumulator_width; ++i)
    {
        for (int j = 0; j < m_hough_accumulator_height; ++j)
        {
            int& m = m_hough_accumulator_width;
            int& n = m_hough_accumulator_height;
            if (m_hough_accumulator_straight_lines.at(kernelIndex(i,j,m,n)) != 0)
            {
                std::vector<std::tuple<int, int, int>> cluster {};
                recursiveClusterResolution(i, j, cluster);
                m_post_threshold_clusters.push_back(cluster);
            }
        }
    }
    std::cout << "Clusters found: " << m_post_threshold_clusters.size() << std::endl;
    int j0 = m_hough_accumulator_height/2;
    for (auto& cluster : m_post_threshold_clusters)
    {
        auto centerOfMass = CgImage::computeCenterOfMass(cluster);
        auto i = std::get<0>(centerOfMass);
        auto j = std::get<1>(centerOfMass);
        auto a = std::get<2>(centerOfMass);
        m_hough_lines.emplace_back(i*m_a5_d0, (j - j0)*m_a5_dr, a);
    }
    m_hough_accumulator_straight_lines.swap(backup);
}

void CgImage::displayReducedAccumulatorVariantA(int aMin)
{
    auto backup = m_hough_accumulator_straight_lines;
    auto oldImagePointer = m_image_data;
    double maxDiscardValue = m_maxAccumulatorValue * (aMin/100.0);
    int accumulatorSize = m_hough_accumulator_width*m_hough_accumulator_height;
    // discard all accumulator values below threshold
    for (int i = 0; i < accumulatorSize; ++i)
    {
        int& value = m_hough_accumulator_straight_lines.at(i);
        if (value <= maxDiscardValue) value = 0;
    }
    displayHoughAccumulator();
    m_hough_accumulator_straight_lines.swap(backup);
}

void CgImage::displayReducedAccumulatorVariantB(int aMin)
{
    auto backup = m_hough_accumulator_straight_lines;
    double maxDiscardValue = m_maxAccumulatorValue * (aMin/100.0);
    auto m = m_hough_accumulator_width;
    auto n = m_hough_accumulator_height;
    int j0 = n/2;
    for (int i = 1; i < m_hough_accumulator_width-1; ++i)
    {
        for (int j = 1; j < m_hough_accumulator_height-1; ++j)
        {
            auto& a = m_hough_accumulator_straight_lines.at(kernelIndex(i,j,m,n));
            if (!(a > maxDiscardValue && isLocalMaximum(m_hough_accumulator_straight_lines, i, j)))
            {
                a = 0;
            }
        }
    }
    displayHoughAccumulator();
    m_hough_accumulator_straight_lines.swap(backup);
}

void CgImage::recursiveClusterResolution(int i, int j, std::vector<std::tuple<int, int, int>>& cluster) 
{
	if (i < 0 || j < 0 || i >= m_hough_accumulator_width || j >= m_hough_accumulator_height)
	{
		return;
	}
	int& votes = m_hough_accumulator_straight_lines.at(kernelIndex(i,j,m_hough_accumulator_width,m_hough_accumulator_height));
	if (votes == 0) 
	{
		return;
	}
	std::tuple<int, int, int> pixel {i, j, votes};
	cluster.push_back(pixel);
	votes = 0;
	recursiveClusterResolution(i-1, j, cluster);  // l
	recursiveClusterResolution(i+1, j, cluster);  // r
	recursiveClusterResolution(i, j-1, cluster);  // t
	recursiveClusterResolution(i, j+1, cluster);  // b
	recursiveClusterResolution(i-1,j-1,cluster);  // tl
	recursiveClusterResolution(i+1,j-1,cluster);  // tr
	recursiveClusterResolution(i-1,j+1,cluster);  // bl
	recursiveClusterResolution(i+1,j+1,cluster);  // br
}

std::tuple<double, double, int> CgImage::computeCenterOfMass(std::vector<std::tuple<int, int, int>>& cluster)
{
    int sum {0};
    std::tuple<double, double, int> maxVotes {0.0, 0.0, 0};
    for (auto& entry : cluster)
    {
        auto i = std::get<0>(entry);
        auto j = std::get<1>(entry);
        auto a = std::get<2>(entry);
        sum += a;
        if (a > std::get<2>(maxVotes)) maxVotes = entry;
    }
    int i0 = std::get<0>(maxVotes);
    int j0 = std::get<1>(maxVotes);
    double i_deviation = 0.0;
    double j_deviation = 0.0;
    for (auto& entry : cluster)
    {
        auto i = std::get<0>(entry);
        auto j = std::get<1>(entry);
        auto a = std::get<2>(entry);
        double weightingFactor = (double)a/(double)sum;
        i_deviation += (double)i * weightingFactor;
        j_deviation += (double)j * weightingFactor;
    }
    int averageVotes = sum/cluster.size();
    return {i_deviation, j_deviation, averageVotes};
}


void CgImage::chooseLinesVariantB(int aMin)
{
    m_hough_lines.clear();
    double maxDiscardValue = m_maxAccumulatorValue * (aMin/100.0);
    auto m = m_hough_accumulator_width;
    auto n = m_hough_accumulator_height;
    int j0 = n/2;
    std::cout << "Max discarded value: " << maxDiscardValue << ". Discarding...\n";
    for (int i = 1; i < m_hough_accumulator_width-1; ++i)
    {
        for (int j = 1; j < m_hough_accumulator_height-1; ++j)
        {
            auto a = m_hough_accumulator_straight_lines.at(kernelIndex(i,j,m,n));
            if (a > maxDiscardValue && isLocalMaximum(m_hough_accumulator_straight_lines, i, j))
            {
                m_hough_lines.emplace_back(i*m_a5_d0, (j - j0)*m_a5_dr, a);
            }
        }
    }
    std::cout << "Sorting lines...\n";
    std::sort(m_hough_lines.begin(), m_hough_lines.end());
}

bool CgImage::isLocalMaximum(std::vector<int>& A, int i, int j)
{
    int m = m_hough_accumulator_width;
    int n = m_hough_accumulator_height;
    int c = A.at(kernelIndex(i,j,m,n));
    int l = A.at(kernelIndex(i-1, j,m,n));
    int r = A.at(kernelIndex(i+1,j,m,n));
    int t = A.at(kernelIndex(i,j-1,m,n));
    int b = A.at(kernelIndex(i,j+1,m,n));
    int tl=A.at(kernelIndex(i-1,j-1,m,n));
    int bl=A.at(kernelIndex(i-1,j+1,m,n));
    int tr=A.at(kernelIndex(i+1,j-1,m,n));
    int br=A.at(kernelIndex(i+1,j+1,m,n));
    return (c>l && c>r && c>t && c>b && c>tl && c>tr && c>bl && c>br);
}

void CgImage::displayHoughAccumulator()
{
    auto oldImageWidth = m_image_width;
    auto oldImageHeight = m_image_height;
    auto oldImageData = m_image_data;
    m_image_width = m_hough_accumulator_width;
    m_image_height = m_hough_accumulator_height;
    int accumulatorSize = m_image_width * m_image_height;
    std::vector<unsigned char> normalizedAccumulator(accumulatorSize);
    for (int i = 0; i < accumulatorSize; ++i)
    {
        normalizedAccumulator[i] = (unsigned char)(255.0*((double)m_hough_accumulator_straight_lines[i]/m_maxAccumulatorValue));
    }
    m_image_data = normalizedAccumulator.data();
    createTexture();
    m_image_width = oldImageWidth;
    m_image_height = oldImageHeight;
    m_image_data = oldImageData;
}

void CgImage::displayHoughLines()
{
    constexpr double epsilon = 0.00001;
    int size = m_image_width*m_image_height;
    m_bresenham_image.assign(m_image_data, m_image_data+size);

    for (auto& l : m_hough_lines)
    {
        std::vector<std::pair<double, double>> candidates {};
        std::vector<std::pair<int, int>> endpoints {};
        double c = std::cos(l.theta);
        double s = std::sin(l.theta);
        double r = l.r + (m_image_width/2)*c + (m_image_height/2)*s;
        if (std::abs(s) > epsilon)
        {
            candidates.emplace_back(0, r/s);
            candidates.emplace_back(m_image_width-1, (r-(m_image_width-1)*c)/s);
        }
        if (std::abs(c) > epsilon)
        {
            candidates.emplace_back(r/c, 0);
            candidates.emplace_back((r - (m_image_height-1) * s) / c, m_image_height-1);
        }
            
        for (auto& p : candidates)
        {
            double x = std::get<0>(p);
            double y = std::get<1>(p);
            if (x >= 0 && x <= m_image_width-1 && y >= 0 && y <= m_image_height-1)
            {
                endpoints.emplace_back(std::round(x), std::round(y));
            }
        }
        if (endpoints.size() == 2)
        {
            auto x1 = std::get<0>(endpoints.at(0));
            auto y1 = std::get<1>(endpoints.at(0));
            auto x2 = std::get<0>(endpoints.at(1));
            auto y2 = std::get<1>(endpoints.at(1));
            bresenhamLines(m_bresenham_image, x1, y1, x2, y2);
        }
    }
    auto oldImageData = m_image_data;
    m_image_data = m_bresenham_image.data();
    createTexture();
    m_image_data = oldImageData;
}

void CgImage::bresenhamLines(std::vector<unsigned char>& out, int x1, int y1, int x2, int y2)
{
    int dx = std::abs(x2 - x1);
    int dy = -std::abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int error = dx + dy;
    int u = x1;
    int v = y1;
    while (true)
    {
        //m_bresenham_image.at(pixelIndex(u,v)) = std::abs(m_bresenham_image.at(pixelIndex(u,v)) - 255);
        m_bresenham_image.at(pixelIndex(u,v)) = 0;
        if (u == x2 && v == y2) break;
        int e2 = 2*error;
        if (e2 >= dy)
        {
            error += dy;
            u += sx;
        }
        if (e2 <= dx) 
        {
            error += dx;
            v += sy;
        }
    }
}

void CgImage::printLineParams()
{
    std::cout << "-----------------------\n";
    for (auto& l : m_hough_lines)
    {
        std::cout << "Line: Theta=" << l.theta << " rho=" << l.r << " a=" << l.a << std::endl;
    }
    std::cout << "-----------------------\n";
}

//==================================================================================
//==================================== Helpers =====================================
//==================================================================================
// Simple helper function to load an image into unsigned char* with common settings
bool CgImage::LoadFromFile(const char* filename)
{
    deleteImage();
    deleteOrigImage();
    
    int orig_num_channels;
    
    // set desired number of channels
    m_channels=3;
    
    // Load from file
    unsigned char* image_data = stbi_load(filename, &m_image_width, &m_image_height, &orig_num_channels, 4);
    if (image_data == NULL)
        return false;
    
    m_image_data = new unsigned char[m_image_width*m_image_height*m_channels];
    
    
    for(unsigned int i=0;i<m_image_width*m_image_height;i++)
    {
        m_image_data[m_channels*i]=image_data[4*i];
        m_image_data[m_channels*i+1]=image_data[4*i+1];
        m_image_data[m_channels*i+2]=image_data[4*i+2];
    }
    
    stbi_image_free(image_data);
    
    storeOriginalImage();
    createTexture();
    m_image_dirty = true;
    return true;
}


/********************************************************************
*
*
*   OpenGl stuff, alles was hier unten steht muss nicht angefasst werden
*
*
****************************************************************************************************/

GLuint& CgImage::getImageTexture()
{
   return m_image_texture;
}



// OpenGL helper function to convert unsigned char* into OpenGL Texture
// not necessary to unterstand
void CgImage::createTexture()
{
    
    
    
    // Create a OpenGL texture identifier

    glGenTextures(1, &m_image_texture);
    glBindTexture(GL_TEXTURE_2D, m_image_texture);

    // Setup filtering parameters for display
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); // This is required on WebGL for non power-of-two textures
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // Same


    
    // Upload pixels into texture
#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
    //glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
#endif
    switch (m_channels) {
        case 1:
        {
            unsigned char* rgb_image_data = new unsigned char[m_image_width*m_image_height*3];
            for(unsigned int i=0;i<m_image_width*m_image_height;i++)
            {
                rgb_image_data[3*i]=  m_image_data[i];
                rgb_image_data[3*i+1]=m_image_data[i];
                rgb_image_data[3*i+2]=m_image_data[i];
            }
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m_image_width, m_image_height, 0, GL_RGB, GL_UNSIGNED_BYTE, rgb_image_data);
            delete [] rgb_image_data;
            break;
        }
        case 3:
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m_image_width, m_image_height, 0, GL_RGB, GL_UNSIGNED_BYTE, m_image_data);
            break;
        case 4:
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_image_width, m_image_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, m_image_data);
            break;
        default:
            break;
    }
    
}

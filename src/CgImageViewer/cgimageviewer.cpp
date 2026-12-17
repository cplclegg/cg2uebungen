#include "cgimageviewer.h"
#include "imgui.h"

CgImageViewer::CgImageViewer()
{
    a1_cross_color = ImVec4(1.f, 0.f, 0.f, 1.00f);
    a1_linewidth=0;
    gui_current_path="";
    show_demo_window=false;
    m_filter_coefficients = std::vector<int>(m_filter_horizontal*m_filter_vertical, 1);
}

CgImageViewer::CgImageViewer(std::string current_path)
{
    gui_current_path=current_path;
    show_demo_window=false;
    m_filter_coefficients = std::vector<int>(m_filter_horizontal*m_filter_vertical, 1);
}


CgImageViewer::~CgImageViewer()
{
    
}

void CgImageViewer::initGUI()
{
    
}

void CgImageViewer::showGUI(int windowsize_x, int windowsize_y)
{
    //Load and show test Image
    ImGui::SetNextWindowPos(ImVec2(10,10));
    ImGui::SetNextWindowSize(ImVec2(windowsize_x/2-20,windowsize_y-20));
    createTestImageView();
   
    if(show_demo_window)
    {
        ImGui::SetNextWindowPos(ImVec2(windowsize_x/2+10,10));
        ImGui::SetNextWindowSize(ImVec2(windowsize_x/2-20,windowsize_y/3));
    }
    else
    {
        ImGui::SetNextWindowPos(ImVec2(windowsize_x/2+10,10));
        ImGui::SetNextWindowSize(ImVec2(windowsize_x/2-20,windowsize_y-20));
    }
    
    // create gui for all exercises, see mygui.h for details
    createAufgabenTabBar();
    
    // Show the big demo window (Most of the sample code is in ImGui::ShowDemoWindow()!
    // You can browse its code to learn more about Dear ImGui!).
    ImGui::SetNextWindowPos(ImVec2(windowsize_x/2+10,windowsize_y/3+20));
    ImGui::SetNextWindowSize(ImVec2(windowsize_x/2-20,windowsize_y/3*2-30));
    if(show_demo_window)
        ImGui::ShowDemoWindow(&show_demo_window);
    ImGui::Render();
}



void CgImageViewer::createTestImageView()
{
    ImGui::Begin("Test Image");
    ImGui::Text("Select Image:");

    const char* items[] = {
        "../images/Lena.png",
        "../images/chess.png",
        "../images/desert.png",
        "../images/street2.jpg",
        "../images/lines.png"
    };
    static int item_current = 0;
         
    ImGui::SameLine();
    if (ImGui::Button("load"))
    {
        imageview_filename = "";
        imageview_filename+=gui_current_path;
        imageview_filename+=(std::string)items[item_current];
        my_image.LoadFromFile(imageview_filename.c_str());
        my_image.convertImageToGreyScale();
        //a2_variance = my_image.imageVariance();
        //a2_mean_intensity = my_image.imageMeanIntensity();

    }

     ImGui::ListBox(" ", &item_current, items, IM_ARRAYSIZE(items), 4);
     ImGui::Image((void*)(intptr_t)my_image.getImageTexture(), ImVec2(my_image.getImageWidth(), my_image.getImageHeight()));
     ImGui::Text("size = %d x %d", my_image.getImageWidth(), my_image.getImageHeight());
     ImGui::End();
}



void CgImageViewer::createAufgabenTabBar()
{
    
    
    
    ImGui::Begin("Wähle Aufgabe");
    
    ImGuiTabBarFlags tab_bar_flags = ImGuiTabBarFlags_None;
    ImGui::BeginTabBar("Wähle Aufgabe", tab_bar_flags);
    
        if (ImGui::BeginTabItem("Aufgabe 1"))
        {
            createAufgabe1Tab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Aufgabe 2"))
        {
            createAufgabe2Tab();
            ImGui::EndTabItem();
        }
        
        if (ImGui::BeginTabItem("Aufgabe 3"))
        {
            createAufgabe3Tab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Aufgabe 4"))
        {
            createAufgabe4Tab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Aufgabe 5"))
        {
            createAufgabe5Tab();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    
    
    ImGui::End();
   
}
void CgImageViewer::createAufgabe1Tab()
{
    ImGui::Text("draw a cross with variable color and linewith");
    ImGui::Text("linewidth: ");
    ImGui::SameLine();
    
    if (ImGui::SliderInt(" ", &a1_linewidth, 0, 30))
        my_image.drawCross(a1_cross_color.x*255,a1_cross_color.y*255,a1_cross_color.z*255,a1_linewidth);
    ImGui::Text("cross color: ");
    ImGui::SameLine();
    if (ImGui::ColorEdit3("", (float*)&a1_cross_color))
        my_image.drawCross(a1_cross_color.x*255,a1_cross_color.y*255,a1_cross_color.z*255,a1_linewidth);
    if (ImGui::Button("convert to grayscale"))
        my_image.convertImageToGreyScale();
    
    ImGui::SameLine();
    if (ImGui::Button("reset image"))
        my_image.resetImage();
}

void CgImageViewer::createAufgabe2Tab()
{
    if (ImGui::Button("Calculate variance and mean intensity (will convert image to greyscale)"))
    {
        my_image.convertImageToGreyScale();
        a2_variance = my_image.imageVariance();
        a2_mean_intensity = my_image.imageMeanIntensity();
    }
    ImGui::Text("Variance: %lf", a2_variance);
    ImGui::SameLine();
    ImGui::Text("Mean intensity: %lf", a2_mean_intensity);
    if(ImGui::Button("Create histogram (will convert image to greyscale)"))
    {
        my_image.convertImageToGreyScale();
        my_image.histogram(a2_histogram, 256);
    }
    ImGui::PlotHistogram("##histogram", a2_histogram, 256, 0, NULL, 0.0f, FLT_MAX, ImVec2(0, 80.0f));
    if (ImGui::SliderFloat("Contrast", &a2_contrastFactor, 0, 5.0f))
    {
        my_image.convertImageToGreyScale();
        my_image.changeContrast(a2_contrastFactor, a2_histogram);
    }
    if (ImGui::SliderInt("Brightness", &a2_brightnessValue, -255, 255))
    {
        my_image.convertImageToGreyScale();
        my_image.changeBrightness(a2_brightnessValue, a2_histogram);
    }
    if (ImGui::SliderInt("Bit depth", &a2_bitDepth, 1, 8))
    {
        my_image.convertImageToGreyScale();
        my_image.changeBitDepth(a2_bitDepth, a2_histogram);
    }
    ImGui::Text("Robust automatic contrast:");
    if (ImGui::SliderFloat("S_low", &a2_s_low, 0.0f, 1.0f))
    {
        my_image.convertImageToGreyScale();
        my_image.robustAutoContrast(a2_s_low, a2_s_high, a2_histogram);
    }
    if (ImGui::SliderFloat("S_high", &a2_s_high, 0.0f, 1.0f))
    {
        my_image.convertImageToGreyScale();
        my_image.robustAutoContrast(a2_s_low, a2_s_high, a2_histogram);
    }
}
void CgImageViewer::createAufgabe3Tab()
{
    bool filterChanged = ImGui::InputInt("x", &m_filter_horizontal, 2, 10);
    filterChanged |= ImGui::InputInt("y", &m_filter_vertical, 2, 10);
    m_filter_horizontal = std::min(std::max(1, m_filter_horizontal), 11);
    m_filter_vertical = std::min(std::max(1, m_filter_vertical), 11);
    if (filterChanged)
    {
        m_filter_coefficients.assign(m_filter_horizontal*m_filter_vertical, 1);
    }
    drawTable(m_filter_horizontal, m_filter_vertical);
    ImGui::RadioButton("None", &m_edge_handling, EDGE_HANDLING_NONE);
    ImGui::RadioButton("Zero pad", &m_edge_handling, EDGE_HANDLING_ZERO_PAD);
    ImGui::RadioButton("Constant", &m_edge_handling, EDGE_HANDLING_CONSTANT);
    ImGui::RadioButton("Mirror", &m_edge_handling, EDGE_HANDLING_MIRROR);
    if (ImGui::Button("Apply filter"))
    {
        my_image.filterImage(m_filter_coefficients, m_filter_horizontal, m_filter_vertical, m_edge_handling);
    }
    ImGui::InputDouble(" Sigma", &a3_sigma, 0.5, 1.0, "%.3f", 0);
    if (ImGui::Button("Apply gaussian Filter"))
    {
        my_image.gaussianFilterImage(a3_sigma);
    }
    if (ImGui::Button("Reset image"))
    {
        my_image.resetToOriginal();
    }

}
void CgImageViewer::createAufgabe4Tab()
{
    bool filterChanged = ImGui::InputInt("x", &m_filter_horizontal, 2, 10);
    filterChanged |= ImGui::InputInt("y", &m_filter_vertical, 2, 10);
    m_filter_horizontal = std::min(std::max(1, m_filter_horizontal), 11);
    m_filter_vertical = std::min(std::max(1, m_filter_vertical), 11);
    if (filterChanged)
    {
        m_filter_coefficients.assign(m_filter_horizontal*m_filter_vertical, 1);
    }
    drawTable(m_filter_horizontal, m_filter_vertical);
    if (ImGui::Button("Kernel Edge Detection"))
    {
        //my_image.gaussianFilter(1.4);
        my_image.filterImage(m_filter_coefficients, m_filter_horizontal, m_filter_vertical, EDGE_HANDLING_CONSTANT, a4_showBidirectionalMagnitudes, true);
    }
    ImGui::SameLine();
    ImGui::Checkbox("2D Edge Detection with Magnitude render", &a4_showBidirectionalMagnitudes);
    if(ImGui::InputDouble("Sigma", &a4_sigma, 0.1, 1.0, "%.2f", 0))
    {
        my_image.setCannySigmaDirty();
    }
    if (ImGui::InputDouble("Threshold low", &a4_tlow, 0.1, 1.0, "%.2f", 0))
    {
        my_image.setCannyThreshLowDirty();
    }
    if (ImGui::InputDouble("Threshold high", &a4_thigh, 0.1, 1.0, "%.2f", 0))
    {
        my_image.setCannyThreshHighDirty();
    }

    if (ImGui::Button("Canny Edge Detection"))
    {
        my_image.cannyEdgeDetector(a4_sigma, a4_tlow, a4_thigh);
        my_image.displayCannyEdges();
    }
    ImGui::InputDouble("USM-Sigma", &a4_2b_sigma, 0.1, 1.0, "%.2f", 0);
    ImGui::SliderFloat("Weight", &a4_weight, 0.2, 4.0, "%.2f", 0);
    if (ImGui::Button("USM-Filter"))
    {
        my_image.usmFilter(a4_2b_sigma, a4_weight);
    }
    if (ImGui::Button("Reset image"))
    {
        my_image.resetToOriginal();
    }
}
void CgImageViewer::createAufgabe5Tab()
{
    ImGui::Text("Parameters for canny edge detection pass");
    if(ImGui::InputDouble("Sigma", &a4_sigma, 0.1, 1.0, "%.2f", 0))
    {
        my_image.setCannySigmaDirty();
    }
    if (ImGui::InputDouble("Threshold low", &a4_tlow, 0.1, 1.0, "%.2f", 0))
    {
        my_image.setCannyThreshLowDirty();
    }
    if (ImGui::InputDouble("Threshold high", &a4_thigh, 0.1, 1.0, "%.2f", 0))
    {
        my_image.setCannyThreshHighDirty();
    }
    ImGui::Text("Parameters for the hough transformation");
    ImGui::SliderInt("Angular steps", &a5_angularSteps, 30, 720, "%d", 0);
    ImGui::SliderInt("Radial steps", &a5_radialSteps, 100, 3000, "%d", 0);
    if(ImGui::Button("Display hough accumulator (normalized)"))
    {
        my_image.houghAccumulatorStraightLine(a4_sigma, a4_tlow, a4_thigh, a5_angularSteps, a5_radialSteps);
        my_image.displayHoughAccumulator();
    }
    if(ImGui::Button("Display reduced hough accumulator Variant A"))
    {
        my_image.houghAccumulatorStraightLine(a4_sigma, a4_tlow, a4_thigh, a5_angularSteps, a5_radialSteps);
        my_image.displayReducedAccumulatorVariantA(a5_threshold);
    }
    if(ImGui::Button("Display reduced hough accumulator Variant B"))
    {
        my_image.houghAccumulatorStraightLine(a4_sigma, a4_tlow, a4_thigh, a5_angularSteps, a5_radialSteps);
        my_image.displayReducedAccumulatorVariantB(a5_threshold);
    }
    ImGui::SliderInt("Relative threshold %", &a5_threshold, 1, 100, "%d", 0);
    if (ImGui::Button("Display detected lines with Variant A thresholding"))
    {
        my_image.houghAccumulatorStraightLine(a4_sigma, a4_tlow, a4_thigh, a5_angularSteps, a5_radialSteps);
        my_image.chooseLinesVariantA(a5_threshold);
        my_image.printLineParams();
        my_image.displayHoughLines();
    }
    if (ImGui::Button("Display detected lines with Variant B thresholding"))
    {
        my_image.houghAccumulatorStraightLine(a4_sigma, a4_tlow, a4_thigh, a5_angularSteps, a5_radialSteps);
        my_image.chooseLinesVariantB(a5_threshold);
        my_image.printLineParams();
        my_image.displayHoughLines();
    }
    if (ImGui::Button("Reset image"))
    {
        my_image.resetToOriginal();
    }
}

void CgImageViewer::drawTable(int c, int r)
{
    if (ImGui::BeginTable("Filterparameter", c))
    {
        for (int row = 0; row < r; ++row)
        {
            ImGui::TableNextRow();
            ImGui::PushID(row);
            for (int col = 0; col < c; ++col)
            {
                ImGui::TableSetColumnIndex(col);
                ImGui::PushID(col);
                ImGui::InputInt("##coeff", &m_filter_coefficients[tableIndex(col, row)], 0);
                ImGui::PopID();
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}
int CgImageViewer::tableIndex(const int x, const int y) const
{
    return y*m_filter_horizontal + x;
}

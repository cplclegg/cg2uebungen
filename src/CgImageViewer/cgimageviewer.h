#ifndef CG_IMAGEVIEWER_H
#define CG_IMAGEVIEWER_H

#include <string>
#include <vector>

#include "cgbasegui.h"
#include "cgimage.h"
#include "EdgeHandling.h"
class CgImageViewer : public CgBaseGui
{

public:
    
    CgImageViewer(std::string current_path);
    CgImageViewer();
    ~CgImageViewer();
    
    void showGUI(int windowsize_x,int windowsize_y);
    void initGUI();
    void renderObjects(){};
    
private:
    
    void createTestImageView();
    void createAufgabenTabBar();
    void createAufgabe1Tab();
    void createAufgabe2Tab();
    void createAufgabe3Tab();
    void createAufgabe4Tab();
    void createAufgabe5Tab();
    
    // variables for gui
    bool show_demo_window;
    std::string gui_current_path;
    CgImage my_image;
    
    // variables for imageview
    std::string imageview_filename;
    
    // variables for Aufgabe 1
    ImVec4 a1_cross_color;
    int a1_linewidth;

    // variables for Aufgabe 2
    float a2_contrastFactor {1.0f};
    int a2_brightnessValue {0};
    double a2_variance {0};
    double a2_mean_intensity {0};
    float a2_histogram[256];
    int a2_bitDepth {8};
    float a2_s_low {0.0f};
    float a2_s_high {0.0f};

    // variables and functions for Aufgabe 3
    int m_filter_horizontal {3};
    int m_filter_vertical {3};
    std::vector<int> m_filter_coefficients {};
    void drawTable(int c, int r);
    int tableIndex(const int x, const int y) const;
    int m_edge_handling = EDGE_HANDLING_NONE;
    double a3_sigma {};

    //variables and function for Aufgabe 4
    double a4_sigma {1.4};
    double a4_tlow {5.0};
    double a4_thigh {15.0};
    double a4_2b_sigma {1.4};
    float a4_weight {2.1};
    bool a4_showBidirectionalMagnitudes {false};
    //variable and functions for Aufgabe 5
    int a5_threshold {50};
    int a5_angularSteps {180};
    int a5_radialSteps {1000};
};

#endif

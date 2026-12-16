//
// Created by tomnir on 16.12.26.
//

#ifndef CGTOOLKIT_LINEHNF_H
#define CGTOOLKIT_LINEHNF_H
struct HoughLine
{
    double theta;
    double r;
    int a;
    HoughLine(double theta, double r, int a)
        : theta {theta}
        , r {r}
        , a {a}
    {}
    bool operator<(const HoughLine& rhs) const
    {
        return a < rhs.a;
    }
};
#endif //CGTOOLKIT_LINEHNF_H
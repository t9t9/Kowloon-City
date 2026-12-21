#pragma once
#include "height_patch.hpp"
#include <cmath>
#include <algorithm>
#include <vector>

namespace gamegpt {
// Rectilinear grid with arbitrary spacing. Render, physics and ground
// attachments use the same diagonal and the same four sampled heights.
class HeightField {
    std::vector<float> x,z,y;
    static int span(const std::vector<float>& axis,float v) {
        return std::clamp(int(std::upper_bound(axis.begin(),axis.end(),v)-axis.begin())-1,0,int(axis.size())-2);
    }
    float h(int i,int j) const { return y[j*x.size()+i]; }
public:
    template<class Sample>
    void reset(const std::vector<float>& xs,const std::vector<float>& zs,Sample height) {
        x=xs;z=zs;y.resize(x.size()*z.size());
        for(size_t j=0;j<z.size();j++)for(size_t i=0;i<x.size();i++)
            y[j*x.size()+i]=height(x[i],z[j]);
    }
    float sample(float px,float pz) const {
        int i=span(x,px),j=span(z,pz);
        float a=std::clamp((px-x[i])/(x[i+1]-x[i]),0.f,1.f);
        float b=std::clamp((pz-z[j])/(z[j+1]-z[j]),0.f,1.f);
        return a>b?h(i,j)*(1-a)+h(i+1,j+1)*b+h(i+1,j)*(a-b)
                  :h(i,j)*(1-b)+h(i+1,j+1)*a+h(i,j+1)*(b-a);
    }
    godot::Vector3 vertex(int i,int j) const {return {x[i],h(i,j),z[j]};}
    godot::Vector3 normal(int i,int j) const {
        int left=std::max(i-1,0),right=std::min(i+1,int(x.size())-1);
        int back=std::max(j-1,0),front=std::min(j+1,int(z.size())-1);
        return godot::Vector3((h(left,j)-h(right,j))/(x[right]-x[left]),1.f,
                              (h(i,back)-h(i,front))/(z[front]-z[back])).normalized();
    }
};
}


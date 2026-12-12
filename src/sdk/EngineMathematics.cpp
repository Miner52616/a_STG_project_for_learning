#include "sdk/EngineMathematics.h"
#include <math.h>

Vector2f operator*(float scalar,const Vector2f& vec)
{
    return vec*scalar;
}

Vector2i operator*(int scalar,const Vector2i& vec)
{
    return vec*scalar;
}

Vector2f::Vector2f(float x,float y):
    x_(x),y_(y)
{
    ;
}

Vector2f Vector2f::operator-(const Vector2f& other) const
{
    return Vector2f(x_-other.x_,y_-other.y_);
}

Vector2f Vector2f::operator+(const Vector2f& other) const
{
    return Vector2f(x_+other.x_,y_+other.y_);
}

Vector2f Vector2f::operator*(float scalar) const
{
    return Vector2f(x_*scalar,y_*scalar);
}

Vector2f Vector2f::operator/(float scalar) const
{
    return Vector2f(x_/scalar,y_/scalar);
}

Vector2i::Vector2i(int x,int y):
    x_(x),y_(y)
{
    ;
}

Vector2i Vector2i::operator-(const Vector2i& other) const
{
    return Vector2i(x_-other.x_,y_-other.y_);
}

Vector2i Vector2i::operator+(const Vector2i& other) const
{
    return Vector2i(x_+other.x_,y_+other.y_);
}

Vector2i Vector2i::operator*(int scalar) const
{
    return Vector2i(x_*scalar,y_*scalar);
}

Vector2i Vector2i::operator/(int scalar) const
{
    return Vector2i(x_/scalar,y_/scalar);
}

Vector2f miner::roundwithCenter(Vector2f center,Vector2f point,float angle)
{
    float rad=angle*3.1415926/180;
    float cos_value=std::cos(rad);
    float sin_value=std::sin(rad);

    Vector2f translated_point=point-center;

    float rotated_x=translated_point.x_*cos_value-translated_point.y_*sin_value;
    float rotated_y=translated_point.x_*sin_value+translated_point.y_*cos_value;

    Vector2f rotated_point(rotated_x,rotated_y);

    return rotated_point+center;
}
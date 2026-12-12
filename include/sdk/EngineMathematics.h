#pragma once

class Vector2f
{
friend Vector2f operator*(float scalar,const Vector2f& vec);
public:
    float x_=0;
    float y_=0;

public:
    Vector2f operator-(const Vector2f& other) const;
    Vector2f operator+(const Vector2f& other) const;
    Vector2f operator*(float scalar) const;
    Vector2f operator/(float scalar) const;
    
    Vector2f(){;};
    Vector2f(float x,float y);
};

class Vector2i
{
friend Vector2i operator*(int scalar,const Vector2i& vec);
public:
    int x_=0;
    int y_=0;

public:
    Vector2i operator-(const Vector2i& other) const;
    Vector2i operator+(const Vector2i& other) const;
    Vector2i operator*(int scalar) const;
    Vector2i operator/(int scalar) const;

    Vector2i(){;};
    Vector2i(int x,int y);
};

Vector2f operator*(float scalar,const Vector2f& vec);
Vector2i operator*(int scalar,const Vector2i& vec);

namespace miner
{
    Vector2f roundwithCenter(Vector2f center,Vector2f point,float angle);
}
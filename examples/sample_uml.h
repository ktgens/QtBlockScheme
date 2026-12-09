#pragma once

class IShape
{
public:
    virtual void draw() = 0;
    virtual double area() = 0;
};

class Circle : public IShape
{
public:
    void draw();
    double area();

private:
    double radius;
};

class Rectangle : public IShape
{
public:
    void draw();
    double area();

private:
    double width;
    double height;
};

class Canvas
{
public:
    void render();
    void clear();

private:
    int count;
};

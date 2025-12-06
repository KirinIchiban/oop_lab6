#ifndef POINT_H
#define POINT_H
#include <iostream>
#include <cmath>
#include <memory>


class Point {
private:
    unsigned int  x, y;

public:
    Point() : x(0), y(0) {}
    Point(unsigned int x, unsigned int y) : x(x), y(y) {
        check_fit(x, y);
    }

    int get_x() const { return x; }
    int get_y() const { return y; }
    void check_fit(unsigned int x, unsigned int y) const {
        if (x > 500 || y > 500) {
            throw std::out_of_range("Out of area");
        } 
    }

    void set_coords(int nx, int ny) {
        check_fit(nx, ny);  
        x = nx;
        y = ny;
    }

    double dist(const Point& other) const {
        int dx = x - other.x;
        int dy = y - other.y;
        return sqrt(dx * dx + dy * dy);
    }

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Point& other) const {
        return !(*this == other);
    }

    friend std::ostream &operator<<(std::ostream &os, const Point &p) {
        os << p.x << " " << p.y;
        return os;
    }

    ~Point() = default;

};

#endif
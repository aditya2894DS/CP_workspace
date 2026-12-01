#include <bits/stdc++.h>
using namespace std;

struct Rectangle
{
    int width, height;

    int area()
    {
        return width * height;
    }

    void scale(int k)
    {
        width *= k;
        height *= k;
    }
};

int main()
{
    Rectangle r1{11, 22};
    cout << r1.area() << endl;
    r1.scale(2);
    cout << r1.area() << endl;

    return 0;
}
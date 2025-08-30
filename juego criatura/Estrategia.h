#pragma once
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>
using namespace std;
class EstrategiaMovimiento {
public:
    virtual void mover(int& x, int& y) = 0;
    virtual ~EstrategiaMovimiento() {}
};
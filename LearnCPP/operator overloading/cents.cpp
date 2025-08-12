#include "cents.h"

Cents operator+(const Cents&a,const Cents&b){
    return a.getCents() + b.getCents();
}
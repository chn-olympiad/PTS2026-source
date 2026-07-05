#include "starmap.h"

namespace MZMTab{
int p;
using namespace std;
vector<vector<int> > toinvert;
int t=0;
void myreport(int c){
    t=c;
}
void myinvert(vector<int> d){
    if(toinvert.size()<p){
        toinvert.push_back(d);
    }
}
void output(){
    report(t);
    for(auto y:toinvert){
        invert(y);
    }
}
}
#define report MZMTab::myreport
#define invert MZMTab::myinvert
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    MZMTab::p=p;
    MZMTab::toinvert.clear();
    
    MZMTab::output();
}

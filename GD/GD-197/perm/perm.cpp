#include <algorithm>
#include <fstream>
#include <bitset>
#include <vector>
#include <string>
#include <array>
#include <set>

#include "perm.h"

#define fori(i,a,b)     for(int i=(a);i<=(b);i++)
#define fori0(i,a,b)    for(int i=(a);i<(b);i++)
#define ford(i,a,b)     for(int i=(a);i>=(b);i--)
#define rgany(a,l,r)    (a).begin()+(l),(a).begin()+(r)
#define rgall(a,l,r)    (a).begin(),(a).end()
#define rgcnt(a,n)      rgany(a,0,n)
#define rgo1(a,n)       rgany(a,1,(n)+1)

using namespace std;

void init(int c,int t){}
int qry(int l,int r)
{
    if(r<l)
        return 0;
    return query(l,r);
}
vector<int> perm(int n)
{
    vector<int> res(n,-1),vp({1<<29}),vn({1<<29});
    set<int> va;
    fori0(i,0,n)
        va.insert(i);
    int i0=n;
    while(vn.back())
        vn.push_back(qry(0,--i0-1));
    fori0(i,0,i0)
        vp.push_back(qry(i+1,n-1));
    for(int i:vp)
        va.erase(i);
    for(int i:vn)
        va.erase(i);
    int l=i0-1,r=i0;
    auto minv=[&va]()
    {
        int a=*va.begin();
        va.erase(va.begin());
        return a;
    };
    while(r-l-1<n)
        if(vp.back()<vn.back())
            res[l--]=(vp.back()==vp[vp.size()-2]?minv():vp.back()),vp.pop_back();
        else
            res[r++]=(vn.back()==vn[vn.size()-2]?minv():vn.back()),vn.pop_back();
    return res;
}

// ifstream cin(".in");
// ofstream cout(".out");

// int main()
// {
//     ios::sync_with_stdio(false);
//     return 0;
// }
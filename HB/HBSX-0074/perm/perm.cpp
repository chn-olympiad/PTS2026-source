#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int MAXN=30005;
struct Node
{
    int a,b;
    bool operator < (Node i) const{
        return a<i.a;
    }
};
set <Node> s[MAXN];
void init(int c, int t) {
    return;
}
int find0(int lef,int l,int r,int k){
    int leftt=l,rightt=r;
    while (leftt<=rightt)
    {
        int midd=(leftt+rightt)/2;
        int tmp=query(lef,midd);
        if (tmp>k) rightt=midd-1;
        else leftt=midd+1;
    }
    return leftt;
}
int findlef(int lef,int l,int r,int k){
    int leftt=l,rightt=r,midd;
    for ( midd=l;midd<=r;midd++)
    {
        int tmp=query(lef,midd);
        if (tmp>k) break;
    }
    return midd;
}
int findrig(int rig,int l,int r,int k){
    int leftt=l,rightt=r,midd;
    for ( midd=r;midd>=l;midd--)
    {
        int tmp=query(midd,rig);
        if (tmp>k) break;
    }
    return midd;
}
int a[MAXN],cur;
int answ[MAXN],vis[MAXN],maxnow;
vector <int> v;
std::vector<int> perm(int n) {
    memset(vis,0,sizeof(vis));
    cur=0;
    for (int i=1;i<=n;i++) s[i].clear();
    int plc=find0(0,0,n-1,0); answ[plc]=0;
    int l1=0,r1=plc-1,l2=plc+1,r2=n-1,lst=0,nownd=1;
    maxnow=n-1;vis[0]=1;
    while (nownd<=n-1)
    {
        if (query(l1,l2-1)>nownd) 
        {
            int rr=r1;
            r1=findrig(l2-1,l1,r1,nownd);
            for (int i=r1;i<=rr;i++)
            {
                while (vis[lst]&&lst<=nownd) lst++; 
                if (vis[lst]) vis[maxnow]=1,answ[i]=maxnow,maxnow--;
                else answ[i]=lst,vis[lst]=1;
            }
            r1--;
        }
        else
        {
            int ll=l2;
            l2=findlef(r1+1,l2,r2,nownd);
            for (int i=ll;i<=l2;i++)
            {
                while (vis[lst]&&lst<=nownd) lst++; 
                if (vis[lst]) vis[maxnow]=1,answ[i]=maxnow,maxnow--;
                else answ[i]=lst,vis[lst]=1;   
            }
            l2++;
        }
        lst=nownd+1;
        nownd=query(r1+1,l2-1);
    }
    v.clear();
    for (int i=0;i<=n-1;i++) v.push_back(answ[i]);
    return v;
    //return std::vector<int>{4, 2, 5, 3, 0, 1};
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
//fuck u wocaonimadaimanengli
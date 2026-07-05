#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pow power
using namespace std;
void init(int c, int t) {
    return;
}
namespace sub3
{
    const int N=505;
    set<int> e[N];
    vector<vector<int> > ans;
    void opr(vector<int> t)
    {
        // cout<<t[0]<<" "<<t[1]<<" "<<t[2]<<endl;
        ans.push_back(t);
        for(int i=0;i<t.size();i++)
            for(int j=i+1;j<t.size();j++)
            {
                int x=t[i],y=t[j];
                if(e[x].count(y)) e[x].erase(y);
                else e[x].insert(y);
                swap(x,y);
                if(e[x].count(y)) e[x].erase(y);
                else e[x].insert(y);
            }
    }
    void solve(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
    {
        ans.clear();
        for(int i=1;i<=n;i++) e[i].clear();
        for(int i=1;i<=n;i++) 
            for(int j=1;j<=n;j++)
                if(i!=j)
                    e[i].insert(j);
        for(int i=0;i<m;i++) e[u[i]].erase(v[i]),e[v[i]].erase(u[i]);
        for(int i=n;i>=1;i--)
        {
            while(e[i].size()>=k-1)
            {
                vector<int> t;
                t.push_back(i);
                auto it=e[i].begin();
                while(t.size()!=k)
                {
                    t.push_back(*it);
                    it=next(it);
                }
                opr(t);
            }
        }
        int lft=0;
        for(int i=1;i<=n;i++) lft+=e[i].size();
        report(n*(n-1)/2-lft/2);
        for(auto v:ans) invert(v);
    }
}
namespace subf
{
    const int N=505;
    int deg[N];
    set<int> e[N];
    vector<vector<int> > ans;
    void opr(vector<int> t)
    {
        // cout<<t[0]<<" "<<t[1]<<" "<<t[2]<<endl;
        ans.push_back(t);
        for(int i=0;i<t.size();i++)
            for(int j=i+1;j<t.size();j++)
            {
                int x=t[i],y=t[j];
                if(e[x].count(y)) e[x].erase(y);
                else e[x].insert(y);
                swap(x,y);
                if(e[x].count(y)) e[x].erase(y);
                else e[x].insert(y);
            }
    }
    void solve(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
    {
        // cout<<n<<" "<<k<<" ";
        if(k%2==0) 
            if(k*(k-1)/2%2==0) report(n*(n-1)/2-(n*(n-1)/2-m)%2);
            else report(n*(n-1)/2);
        for(int i=1;i<=n;i++) deg[i]=n-1;
        for(int i=0;i<m;i++) deg[u[i]]--,deg[v[i]]--;
        int tmp=0;
        for(int i=1;i<=n;i++)
            if(deg[i]&1)
                tmp++;
        // cout<<tmp<<" ";
        if(!tmp&&k%4==1) tmp+=4;
        if(k%2==1)
            if(k*(k-1)/2%2==0) 
                if(tmp/2%2==(n*(n-1)/2-m)%2)  report(n*(n-1)/2-tmp/2);
                else  report(n*(n-1)/2-tmp/2-1);
            else  report(n*(n-1)/2-tmp/2);
        if(n<=18||k==2)
        {
            ans.clear();
            for(int i=1;i<=n;i++) e[i].clear();
            for(int i=1;i<=n;i++) 
                for(int j=1;j<=n;j++)
                    if(i!=j)
                        e[i].insert(j);
            for(int i=0;i<m;i++) e[u[i]].erase(v[i]),e[v[i]].erase(u[i]);
            for(int i=n;i>=1;i--)
            {
                while(e[i].size()>=k-1)
                {
                    vector<int> t;
                    t.push_back(i);
                    auto it=e[i].begin();
                    while(t.size()!=k)
                    {
                        t.push_back(*it);
                        it=next(it);
                    }
                    opr(t);
                }
            }
            for(auto v:ans) invert(v);
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    if(k==3) return sub3::solve(n,m,k,p,u,v);
    else return subf::solve(n,m,k,p,u,v);
}
// g++ graders.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
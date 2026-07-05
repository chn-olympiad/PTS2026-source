#include <iostream>
#include <cstring>
#include <algorithm>
#include "perm.h"
using namespace std;
void init(int c,int t) {return;}
struct node {int l,r,id;} p[30001];
bool cmp(node x,node y) {return x.r < y.r;}
int answer1[30001],answer2[30001];
#define lf (x<<1)
#define rt (x<<1|1)
#define midt ((l+r)>>1)
int t[200001];
void init_tree(int x,int l,int r)
{
    t[x] = 0;
    if(l == r) return;
    init_tree(lf,l,midt);
    init_tree(rt,midt+1,r);
}
void add_node(int x,int l,int r,int p)
{
    if(l == r) {t[x] = 1; return;}
    if(p <= midt) add_node(lf,l,midt,p);
    else add_node(rt,midt+1,r,p);
    t[x] = t[lf] + t[rt];
}
int query_pos(int x,int l,int r,int ll,int rr)
{
    if(ll <= l && r <= rr) return t[x];
    int res = 0;
    if(ll <= midt) res += query_pos(lf,l,midt,ll,rr);
    if(rr > midt) res += query_pos(rt,midt+1,r,ll,rr);
    return res;
}
vector<int> perm(int n)
{
    memset(p,0,sizeof(p));
    memset(answer1,0,sizeof(answer1));
    memset(answer2,0,sizeof(answer2));
    vector<int> v;
    for(int i = 0;i < n;i++)
    {
        p[i].id = i;
        v.push_back(0);
    }
    int l,r,p0,ps1,ps2;
    for(int i = 1;i < n;i++)
    {
        answer1[i] = query(i,n-1);
        if(!answer1[i])
        {
            p0 = l = r = i-1;
            p[0].l = p[0].r = i-1;
            break;
        }
    }
    answer1[0] = n; ps1 = answer1[1]; p[ps1].l = p[ps1].r = 0;
    for(int i = p0;i < n-1;i++) answer2[i] = query(0,i);
    answer2[n-1] = n; ps2 = answer2[n-2]; p[ps2].l = p[ps2].r = n-1;
    for(int i = 1;i < n;i++)
    {
        if(i == ps1) {l = 0; continue;}
        if(i == ps2) {r = n-1; continue;}
        if(l != r && answer1[l] > i && answer2[r] > i)
        {
            p[i].l = l+1;
            p[i].r = r-1;
            continue;
        }
        if(l != 0 && answer2[r] > i) // number i is in [1,l-1]
        {
            int l1 = 0,r1 = l-1,mid1;
            while(l1 < r1)
            {
                mid1 = ((l1+r1+1)>>1);
                if(answer1[mid1] <= i) r1 = mid1-1;
                else l1 = mid1;
            }
            p[i].l = p[i].r = l1; l = l1;
        }
        else // number i is in [r+1,n-1]
        {
            int l1 = r+1,r1 = n-1,mid1;
            while(l1 < r1)
            {
                mid1 = ((l1+r1)>>1);
                if(answer2[mid1] <= i) l1 = mid1+1;
                else r1 = mid1;
            }
            p[i].l = p[i].r = l1; r = l1;
        }
    }
    sort(p,p+n,cmp);
    init_tree(1,0,n-1);
    for(int i = 0;i < n;i++)
    {
        int l2 = p[i].l,r2 = p[i].r,mid2,x2;
        while(l2 < r2)
        {
            mid2 = ((l2+r2)>>1);
            x2 = query_pos(1,0,n-1,l2,mid2);
            if(x2 != mid2-l2+1) r2 = mid2;
            else l2 = mid2+1;
        }
        v[l2] = p[i].id; add_node(1,0,n-1,l2);
    }
    return v;
}

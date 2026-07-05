#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
int C;
void init(int c,int t){C=c;return;}
std::vector<int> perm(int n) {
    int l=0,r=0;
    std::vector<int> a(n+2),b(n+2);
    for(int i=0;i<n;i++)a[i]=-1,b[i]=-1;
    l=0,r=n-1;
    if(C==9||C==10){
        l=r=0;
    }else{
        while(l<r){
            int mid=l+r>>1;
            if(b[mid]==-1)b[mid]=query(0,mid);
            if(b[mid]!=0)r=mid;
            else l=mid+1;
        }
    }
    r=l;a[l]=0;
    if(C<=3){
        int o=0;
        for(int i=1;i<n;i=o){
            int id=l-1,u=0;
            if(id>=0&&b[r]==-1)b[r]=query(0,r);
            if(id>=0&&b[r]>i){
                while(id>=0&&(u=query(id,r))<=i)id--;
                if(id!=-1){
                    a[id]=i;
                    o=u;l=id;
                    continue;
                }
            }
            id=r+1;
            while(id<n&&(u=query(l,id))<=i)id++;
            a[id]=i;
            o=u;r=id;
        }
        vector<int> p(n+2),w;
        for(int i=0;i<n;i++){
            if(a[i]!=-1)p[a[i]]=1;
        }
        for(int i=0;i<n;i++)if(!p[i])w.push_back(i);
        int c=0;
        for(int i=0;i<n;i++){
            if(a[i]==-1)a[i]=w[c++];
        }
        return a;
    }
    if(C==12||C==11){
        for(int i=1;i<n;i++){
            if(b[r]==-1)b[r]=query(0,r);
            if(b[r]>i){
                l--;
                a[l]=i;
            }else{
                r++;
                a[r]=i;
            }
        }
        vector<int> p(n+2),w;
        for(int i=0;i<n;i++){
            if(a[i]!=-1)p[a[i]]=1;
        }
        for(int i=0;i<n;i++)if(!p[i])w.push_back(i);
        int c=0;
        for(int i=0;i<n;i++){
            if(a[i]==-1)a[i]=w[c++];
        }
        return a;
    }
    int o=0;
    for(int i=1;i<n;i=o){
        int id=l-1,u=0;
        if(id>=0&&b[r]==-1)b[r]=query(0,r);
        if(id>=0&&b[r]>i){
            while(id>=0&&(u=query(id,r))<=i)id--;
            if(id!=-1){
                a[id]=i;
                o=u;l=id;
                continue;
            }
        }
        id=r+1;
        while(id<n&&(u=query(l,id))<=i)id++;
        a[id]=i;
        o=u;r=id;
    }
    vector<int> p(n+2),w;
    for(int i=0;i<n;i++){
        if(a[i]!=-1)p[a[i]]=1;
    }
    for(int i=0;i<n;i++)if(!p[i])w.push_back(i);
    int c=0;
    for(int i=0;i<n;i++){
        if(a[i]==-1)a[i]=w[c++];
    }
    return a;
}

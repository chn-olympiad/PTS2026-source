#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){
    return;
}
struct q{
    int x,y,w;
} a[30005];
bool cmp(q s1,q s2){
    return s1.y-s1.x<s2.y-s2.x;
}
std::vector<int> perm(int n){
    int l=0,r=n-1,mid,last=1,flag,maxn;
    for(int i=0;i<n;i++) a[i].w=i;
    std::vector<int> b;
    for(int i=1;i<=n;i++) b.push_back(-1);
    while(l<r){
        int mid=(l+r)/2;
        if(query(l,mid)==0) l=mid+1;
        else r=mid;
    }
    a[0].x=a[0].y=l;
    maxn=query(0,l);
    if(maxn>1) flag=0;
    else{
        flag=1;
        maxn=query(l,n-1);
    }
    while(l>0||r<n-1){
        if(r==n-1){
            l--;
            int tmp=query(l,r);
            if(tmp!=last){
                a[last].x=a[last].y=l;
                for(int i=last+1;i<tmp;i++){
                    a[i].x=l;
                    a[i].y=r;
                }
                last=tmp;
            }
        }
        else if(l==0){
            r++;
            //cout<<1<<endl;
            int tmp=query(l,r);
            if(tmp!=last){
                a[last].x=a[last].y=r;
                for(int i=last+1;i<tmp;i++){
                    a[i].x=l;
                    a[i].y=r;
                }
                last=tmp;
            }
        }
        else{
            if(flag==0){
                while(last<maxn){
                    l--;
                    int tmp=query(l,r);
                    if(tmp!=last){
                        a[last].x=a[last].y=l;
                        for(int i=last+1;i<tmp;i++){
                            a[i].x=l;
                            a[i].y=r;
                        }
                        last=tmp;
                    }
                }
                flag=1;
                maxn=query(l,n-1);
            }
            else{
                while(last<maxn){
                    r++;
                    int tmp=query(l,r);
                    if(tmp!=last){
                        a[last].x=a[last].y=r;
                        for(int i=last+1;i<tmp;i++){
                            a[i].x=l;
                            a[i].y=r;
                        }
                        last=tmp;
                    }
                }
                flag=0;
                maxn=query(0,r);
            }
        }
    }
    sort(a,a+n,cmp);
    for(int i=0;i<n;i++){
        for(int j=a[i].x;j<=a[i].y;j++){
            if(b[j]==-1){
                b[j]=a[i].w;
                break;
            }
        }
    }
    return b;
}

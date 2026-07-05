#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
int C;
void init(int c, int t){
    C=c;
    return;
}
vector<int>perm(int n){
    map<array<int,2>,int>mp;
    mp[{0,n-1}]=n;
    auto ask=[&](int l,int r){
        if(mp.count({l,r}))return mp[{l,r}];
        else return mp[{l,r}]=query(l,r);
    };
    if(C==11||C==12){
        int zero=0;
        vector<int>a(n,-1);
        for(int i=n-2;i>=0;i--){
            int x=ask(0,i);
            a[i+1]=x;
            if(x==0)break;
        }
        for(int i=1;i<n;i++){
            if(a[i-1]!=-1)break;
            int x=ask(i,n-1);
            a[i-1]=x;
            if(x==0)break;
        }
        return a;
    }
    else{
        int zero;
        if(C==9||C==10)zero=0;
        else{
            int l=0,r=n-1;
            while(l<=r){
                int mid=l+r>>1;
                if(ask(0,mid)>=1)zero=mid,r=mid-1;
                else l=mid+1;
            }
        }
        mp[{zero,zero}]=1;
        if(zero==0){
            vector<int>v(n,-1);
            int lst=1;
            v[0]=0;
            for(int i=1;i<n;i++){
                int x=ask(zero,i);
                if(x!=lst){
                    v[i]=lst;
                    lst=x;
                }
            }
            vector<int>s(n);
            for(int i=0;i<n;i++)if(v[i]>=0)s[v[i]]++;
            vector<int>tmp;
            for(int i=0;i<n;i++)if(!s[i])tmp.push_back(i);
            int cnt=0;
            for(int i=0;i<n;i++)if(v[i]==-1)v[i]=tmp[cnt++];
            return v;
        }
        else if(zero==n-1){
            vector<int>v(n,-1);
            int lst=1;
            v[n-1]=0;
            for(int i=n-2;i>=0;i--){
                int x=ask(i,zero);
                if(x!=lst){
                    v[i]=lst;
                    lst=x;
                }
            }
            vector<int>s(n);
            for(int i=0;i<n;i++)if(v[i]>=0)s[v[i]]++;
            vector<int>tmp;
            for(int i=0;i<n;i++)if(!s[i])tmp.push_back(i);
            int cnt=0;
            for(int i=n-1;i>=0;i--)if(v[i]==-1)v[i]=tmp[cnt++];
            return v;
        }
        else{
            vector<int>v(n,-1);
            v[zero]=0;
            int l=zero,r=zero;
            vector<int>tmp;
            while(1){
                int x=ask(l,r);
                if(l==zero&&r==zero&&ask(0,r)<=x||(r!=zero||l!=zero)&&ask(l,n-1)>x){
                    for(int i=r+1;i<n;i++){
                        if(ask(l,i)>x){
                            r=i;
                            v[i]=x;
                            break;
                        }
                        else tmp.push_back(i);
                    }
                }
                else{
                    for(int i=l-1;i>=0;i--){
                        if(ask(i,r)>x){
                            l=i;
                            v[i]=x;
                            break;
                        }
                        else tmp.push_back(i);
                    }
                }
                if(l==0&&r==n-1)break;
            }
            vector<int>s(n);
            for(auto i:v)if(i>=0)s[i]++;
            vector<int>vec;
            for(int i=0;i<n;i++)if(!s[i])vec.push_back(i);
            for(int i=0;i<vec.size();i++)v[tmp[i]]=vec[i];
            return v;
        }
    }
}
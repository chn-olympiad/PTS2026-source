#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int query(int l,int r);
int f;
void init(int c,int t){
    if(9<=c&&c<=10) f=1;
    if(11<=c&&c<=12) f=2;
}
vector<int>perm(int n){
    vector<int>ans(n,-1);
    if(f==1){
        ans[0]=0;
        set<int>s;
        for(int i=1;i<n;i++) s.insert(i);
        for(int i=1,mex=1;i<n;i++){
            int x=query(0,i);
            if(x^mex){
                for(;mex<x;mex++){
                    int p=*prev(s.upper_bound(i));
                    ans[p]=mex;s.erase(p);
                }
                // for(int j=i;~j&&mex<x;j--) if(!~ans[j]) ans[j]=mex,mex++;
            }
        }
        return ans;
    }
    int l=0,r=n-1,p=r,mid;
    auto check=[&](int x){
        return query(0,x);
    };
    while(l<=r) check(mid=l+r>>1)?p=mid,r=mid-1:l=mid+1;
    ans[p]=0;
    if(f==2){
        int l=p,r=p,mex=1;
        for(;mex<n&&l&&r<n-1;){
            int x=query(l-1,r+1),y=query(l,r+1);
            if(x==mex+1){
                if(y==mex+1) ans[r+1]=mex,mex++,r++,ans[r+1]=mex,mex++,r++;
                else ans[l-1]=mex,mex++,l--,ans[l-1]=mex,mex++,l--;
            }else{
                if(y==mex+1) ans[r+1]=mex,mex++,r++,ans[l-1]=mex,mex++,l--;
                else ans[l-1]=mex,mex++,l--,ans[r+1]=mex,mex++,r++;
            }
        }
        for(int i=r+1;i<n;i++){
            int x=query(l,i);
            if(x^mex){
                for(int j=i;j>=l&&mex<x;j--) if(!~ans[j]) ans[j]=mex,mex++;
            }
        }
        for(int i=l-1;~i;i--){
            int x=query(i,r);
            if(x^mex){
                for(int j=i;j<=r&&mex<x;j++) if(!~ans[j]) ans[j]=mex,mex++;
            }
        }
        return ans;
    }else{
        set<int>s;for(int i=0;i<n;i++) if(i^p) s.insert(i);
        int l=p,r=p,mex=1;
        for(int v=0,f=0;mex<n&&l&&r<n-1;){
            if(!f&&(v=query(l,n-1))^mex){
                for(int i=r+1;i<n;i++){
                    int x=query(l,i);
                    if(x^mex){
                        for(;mex<x;mex++){
                            int p=*prev(s.upper_bound(i));
                            ans[p]=mex;s.erase(p);
                        }
                        // for(int j=i;j>=l&&mex<x;j--) if(!~ans[j]) ans[j]=mex,mex++;
                        if(x==v){
                            f=1;
                            r=i;break;
                        }
                    }
                }
            }else{
                f=0;
                for(int i=l-1;~i;i--){
                    int x=query(i,r);
                    if(x^mex){
                        for(;mex<x;mex++){
                            int p=*s.lower_bound(i);
                            ans[p]=mex;s.erase(p);
                        }
                        // for(int j=i;j<=r&&mex<x;j++) if(!~ans[j]) ans[j]=mex,mex++;
                        l=i;break;
                    }
                }
            }
        }
        for(int i=r+1;i<n;i++){
            int x=query(l,i);
            if(x^mex){
                for(;mex<x;mex++){
                    int p=*prev(s.upper_bound(i));
                    ans[p]=mex;s.erase(p);
                }
                // for(int j=i;j>=l&&mex<x;j--) if(!~ans[j]) ans[j]=mex,mex++;
            }
        }
        for(int i=l-1;~i;i--){
            int x=query(i,r);
            if(x^mex){
                for(;mex<x;mex++){
                    int p=*s.lower_bound(i);
                    ans[p]=mex;s.erase(p);
                }
                // for(int j=i;j<=r&&mex<x;j++) if(!~ans[j]) ans[j]=mex,mex++;
            }
        }
        return ans;
    }
}
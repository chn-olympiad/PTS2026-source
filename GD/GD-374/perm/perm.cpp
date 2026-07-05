#include<bits/stdc++.h>
#define rep(i,X,Y) for(int i=(X);i<=(Y);i++)
#define Rep(i,X,Y) for(int i=(X);i<(Y);i++)
#define PII pair<int,int>
#define fr first
#define sc second
#include "perm.h"
using namespace std;
int C,T;
void init(int c, int t) {
    C=c; T=t;
}
namespace sub {
    // map<PII,vector<int>> mp;
    std::vector<int> Main(int n) {
        vector<int> ans(n,-1); 
        vector<bool> vis(n,0);
        set<int> pos;
        Rep(i,0,n) pos.insert(i);
        // mp.clear();
        int lo=0,ro=n-1;
        while(lo<ro) {
            int mid=(lo+ro)>>1;
            if(query(0,mid)>0) ro=mid;
            else lo=mid+1;
        }
        // mp[{lo,ro}].push_back(0);
        ans[lo]=0; pos.erase(lo); vis[0]=true;
        int l=lo,r=ro,lst=1;
        while(lst<n-1) {
            // cout<<"  DEBUG MY perm:  "<<l<<" "<<r<<"  "<<lst<<endl;
            // if(!pos.empty()) {cout<<"    ALL pos:  "; for(auto it:pos) cout<<it<<' '; cout<<endl;}
            // else cout<<"    pos EMPTY"<<endl;
            // system("pause");
            int dir=-2;
            if(l==0) dir=-1;
            else if(r==n-1) dir=n;
            else dir=query(0,r);
            if(dir>lst) {
                // cout<<"TYPE: A"<<endl;
                int tmp=l;
                while(true) {
                    l--;
                    int x=query(l,r);
                    if(x>lst) {
                        ans[l]=lst; pos.erase(l); vis[lst]=true;
                        rep(i,lst+1,x-1) {
                            if(!vis[i]) {
                                ans[*pos.lower_bound(l+1)]=i;
                                pos.erase(pos.lower_bound(l+1));
                                vis[i]=true;
                            }
                        }
                        // mp[{l,l}].push_back(lst);
                        // rep(i,lst+1,x-1) mp[{l+1,tmp-1}].push_back(i);
                        lst=x;
                        break;
                    }
                }
            } else {
                // cout<<"TYPE: B"<<endl;
                int tmp=r;
                while(true) {
                    r++;
                    int x=query(l,r);
                    // cout<<"  R  X:  "<<r<<"  "<<x<<endl;
                    if(x>lst) {
                        ans[r]=lst; pos.erase(r); vis[lst]=true;
                        rep(i,lst+1,x-1) {
                            if(!vis[i]) {
                                ans[*pos.lower_bound(l+1)]=i;
                                pos.erase(pos.lower_bound(l+1));
                                vis[i]=true;
                            }
                        }
                        // mp[{r,r}].push_back(lst);
                        // rep(i,lst+1,x-1) mp[{tmp+1,r-1}].push_back(i);
                        lst=x;
                        break;
                    }
                }
            }
        }
        return ans;
    }
}
namespace sub1 {
    std::vector<int> Main(int n) {
        vector<int> ans(n,-1); 
        vector<bool> vis(n,0);
        set<int> pos;
        Rep(i,0,n) pos.insert(i);
        int lo=0;
        ans[lo]=0; pos.erase(lo); vis[0]=true;
        int l=lo,r=lo,lst=1;
        while(lst<n-1) {
            // cout<<"  DEBUG MY perm:  "<<l<<" "<<r<<"  "<<lst<<endl;
            // if(!pos.empty()) {cout<<"    ALL pos:  "; for(auto it:pos) cout<<it<<' '; cout<<endl;}
            // else cout<<"    pos EMPTY"<<endl;
            // system("pause");
            int tmp=r;
            while(true) {
                r++;
                int x=query(l,r);
                // cout<<"  R  X:  "<<r<<"  "<<x<<endl;
                if(x>lst) {
                    ans[r]=lst; pos.erase(r); vis[lst]=true;
                    rep(i,lst+1,x-1) {
                        if(!vis[i]) {
                            ans[*pos.lower_bound(l+1)]=i;
                            pos.erase(pos.lower_bound(l+1));
                            vis[i]=true;
                        }
                    }
                    // mp[{r,r}].push_back(lst);
                    // rep(i,lst+1,x-1) mp[{tmp+1,r-1}].push_back(i);
                    lst=x;
                    break;
                }
            }
        }
        return ans;
    }
}
namespace sub2 {
    std::vector<int> Main(int n) {
        vector<int> ans(n,-1); 
        int l=0,r=n-1,mx=n-1;
        while(l<r) {
            // cout<<"    "<<l<<" "<<r<<' '<<mx<<endl;
            if(query(l+1,r)==mx) {
                ans[l]=mx;
                l++;
            } else {
                ans[r]=mx;
                r--;
            }
            mx--;
        }
        ans[l]=0;
        return ans;
    }
}
std::vector<int> perm(int n) {
    if(C>=9&&C<=10) return sub1::Main(n);
    else if(C>=11&&C<=12) return sub2::Main(n);
    else return sub::Main(n);
}

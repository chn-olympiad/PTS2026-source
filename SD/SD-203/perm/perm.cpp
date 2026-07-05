#include "perm.h"
#include<bits/stdc++.h>

using namespace std;

void init(int c, int t) {
    return;
}
const int N=6e4+5;
int l[N],r[N];
// int query(int l,int r){
//     cout<<l<<" "<<r<<endl;int x;cin>>x;return x;
// }
std::vector<int> perm(int n) {
    for(int i=0;i<=n+1;i++)
        l[i]=r[i]=0;
    r[0]=n;
    int _0=n-1;
    for(int i=1;i<n;i++){
        r[i]=query(i,n-1);
        if(r[i]==0){
            _0=i-1;
            break;
        }
    }//cerr<<_0<<endl;
    l[n-1]=n;
    for(int i=n-2;i>=_0;i--)
        l[i]=query(0,i);
    vector<int>ans;ans.resize(n);
    fill(ans.begin(),ans.end(),-1);
    ans[_0]=0;
    bool opt=l[_0]>r[_0];
    int L=_0,R=_0;
    int tl=_0,tr=_0;
    int lst=1;
    while(1){
        if(L==0&&R==n-1)
            break;
        if(opt){
            while(r[L]<l[R]){
                while(r[L-1]==r[L])
                    L--;
                L--;
                ans[L]=lst;
                for(lst++;lst<min(r[L],l[R]);lst++){
                    while(tl>L&&ans[tl]!=-1)tl--;
                    if(tl==L)  
                        break;
                    ans[tl]=lst;
                }
                for(;lst<min(r[L],l[R]);lst++){
                    while(tr<R&&ans[tr]!=-1)tr++;
                    if(tr==R)
                        break;
                    ans[tr]=lst;
                }
                // for(int i=1;i<=n;i++)
                //     cerr<<ans[i-1]<<" ";cerr<<endl;
            }
        }else{
            while(r[L]>l[R]){
                while(l[R+1]==l[R])
                    R++;
                R++;
                ans[R]=lst;
                for(lst++;lst<min(r[L],l[R]);lst++){
                    while(tr<R&&ans[tr]!=-1)tr++;
                    if(tr==R)
                        break;
                    ans[tr]=lst;
                }
                for(;lst<min(r[L],l[R]);lst++){
                    while(tl>L&&ans[tl]!=-1)tl--;
                    if(tl==L)  
                        break;
                    ans[tl]=lst;
                }
                // for(int i=1;i<=n;i++)
                //     cerr<<ans[i-1]<<" ";cerr<<endl;
            }
        }opt^=1;//cerr<<lst<<endl;
    }//for(int i=0;i<n;i++)ans[i]-=1;
    for(int i=0;i<n;i++)
        if(ans[i]==-1)
            ans[i]=lst++;
    return ans;
}

// signed main(){
//     int n;cin>>n;
//     vector<int>ans=perm(n);
//     for(int i=1;i<=n;i++)
//         cout<<ans[i-1]<<" ";cout<<endl;
//     return 0;
// }

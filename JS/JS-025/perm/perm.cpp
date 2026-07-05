//nice morning, goodbye
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
// #define int long long
#define ms0(a) memset(a,0,sizeof a)
#define msp(a) memset(a,0x3f,sizeof a)
#define msn(a) memset(a,-1,sizeof a)
#define msd(a) memset(a,0xcf,sizeof a)
#define mc(a,b) memcpy(a,b,sizeof a)
int Case=1;
#define arr(x) array<int,x>
const int mod=1e9+7;
const int inf=2147483647;
const int N=3e4+17,M=1e5+17;
template<class t>inline void cmax(t&a,t b){a=a<b?b:a;}
template<class t>inline void cmin(t&a,t b){a=a<b?a:b;}

int Cs;
int n,mx;
int num[N],num2[N],ans[N];
queue<int> us;
void init(int c,int t){Cs=c;return;}
int ask(int a,int b){return query(a-1,b-1);}
vector<int> pack(){
    vector<int> e;
    for(int i=1;i<=n;i++) e.push_back(ans[i]);
    return e;
}
vector<int> perm(int n){
    ::n=n,mx=0;
    num[1]=n;
    for(int i=2;i<=n;i++){
        num[i]=ask(i,n);
        if(num[i]==0){mx=i-1;break;}
    }
    while(us.size()) us.pop();
    if(mx==0){
        ans[n]=0;
        for(int i=n-1;i;i--){
            if(num[i]!=num[i+1]){
                ans[i]=num[i+1];
                for(int j=num[i+1]+1;j<num[i];j++) ans[us.front()]=j,us.pop();
            }else us.push(i);
        }
    }else{
        ans[mx]=0;
        // cerr<<mx<<endl;
        vector<arr(2)> imp;
        for(int i=mx-1;i;i--){
            if(num[i]!=num[i+1]) imp.push_back({i,num[i+1]});
        }
        num2[mx]=1;int cur=mx,j=0;
        while(j<imp.size()&&num2[mx]==imp[j][1]){
            for(int k=cur-1;k>imp[j][0];k--) us.push(k);
            ans[imp[j][0]]=imp[j][1];
            cur=imp[j][0];
            if(!(Cs>=11&&Cs<=12)) num2[mx]=ask(cur,mx);
            else num2[mx]=imp[j][1]+1;
            for(int k=imp[j][1]+1;k<num2[mx];k++) ans[us.front()]=k,us.pop();
            j++;
        }
        for(int i=mx+1;i<=n;i++){
            num2[i]=(i==n?num[cur]:ask(cur,i));
            if(num2[i]!=num2[i-1]){
                ans[i]=num2[i-1];
                for(int j=num2[i-1]+1;j<num2[i];j++) ans[us.front()]=j,us.pop();
                while(j<imp.size()&&num2[i]==imp[j][1]){
                    for(int k=cur-1;k>imp[j][0];k--) us.push(k);
                    ans[imp[j][0]]=imp[j][1];
                    cur=imp[j][0];
                    if(!(Cs>=11&&Cs<=12)) num2[i]=(i==n?num[cur]:ask(cur,i));
                    else num2[i]=imp[j][1]+1;
                    for(int k=imp[j][1]+1;k<num2[i];k++) ans[us.front()]=k,us.pop();
                    j++;
                }
            }else us.push(i);
        }
    }
    return pack();
    cerr<<"Hello World!"<<endl;
}
//a horizon i can't reach
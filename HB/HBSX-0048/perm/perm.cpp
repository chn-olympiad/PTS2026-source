#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
typedef long long ll;
#define pb push_back
const int N = 3e4+10;
vector<int>a;
int l[N],r[N];
void init(int c,int t){
    return;
}
bool cmp(int x,int y){return a[x-1]<a[y-1];}
vector<int>to;
stack<int>ls,rs,st;
vector<int> perm(int n){
    for(int i=1;i<=n;i++){l[i]=r[i]=0;}
    int mid=1;
    l[n]=n+1;
    for(int i=n-1;i>=1;i--){
        l[i]=query(0,i-1);
        if(l[i]==0){mid=i+1;break;}
    }
    // cout<<l[mid-1]<<endl;
    // cout<<l[mid]<<endl;
    r[1]=n+1;
    for(int i=2;i<=mid;i++){
        r[i]=query(i-1,n-1);
    }
    a.resize(n);to.clear();
    for(int i=0;i<n;i++){a[i]=-1;}
    a[mid-1]=0;
    // cout<<"?"<<mid<<endl;
    int mx=0;
    for(int i=mid-1;i>=1;i--){
        if(r[i]!=r[i+1]){
            a[i-1]=r[i+1];
            mx=max(mx,r[i+1]);
            to.pb(i);
        }
    }
    for(int i=mid+1;i<=n;i++){
        if(l[i]!=l[i-1]){
            a[i-1]=l[i-1];
            mx=max(mx,l[i-1]);
            to.pb(i);
        }
    }mx++;
    while(ls.size()){ls.pop();}
    while(rs.size()){rs.pop();}
    for(int i=1;i<mid;i++){
        if(a[i-1]==-1){ls.push(i);}
    }
    for(int i=n;i>mid;i--){
        if(a[i-1]==-1){rs.push(i);}
    }
    sort(to.begin(),to.end(),cmp);
    for(auto it=to.begin();it!=prev(to.end());it++){
        int y=*it,nxt=*next(it);
        if(y>mid){
            while(rs.size()&&rs.top()<=y){st.push(rs.top());rs.pop();}
        }else{
            while(ls.size()&&ls.top()>=y){st.push(ls.top());ls.pop();}
        }for(int i=a[y-1]+1;i<a[nxt-1];i++){
            a[st.top()-1]=i;st.pop();
        }
    }
    while(rs.size()){st.push(rs.top());rs.pop();}
    while(ls.size()){st.push(ls.top());ls.pop();}
    while(st.size()){a[st.top()-1]=mx;mx++;st.pop();}
    // for(int i=0;i<n;i++){
    //     cout<<a[i]<<" ";
    // }cout<<endl;
    // cout<<"ED"<<endl;
    return a;
}
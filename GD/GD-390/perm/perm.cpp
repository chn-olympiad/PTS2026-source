#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
void init(int c, int t) {
    return;
}
int nl,nr;
map<pair<int,int>,int> mp;
vector<int> v;
int f[N],mx,ans[N],q[N],h,t,cnt;
bool vis[N];
//int query(int l,int r) {
//  cout<<"@"<<l<<" "<<r<<endl;
//  int res;cin>>res;
//  cnt++;
//  return res;
//}
int ask(int l,int r,int typ) {
   //cout<<"#"<<l<<" "<<r<<" "<<typ<<endl;
    if(mp.find(make_pair(l,r))!=mp.end()) return mp[make_pair(l,r)];
    mp[make_pair(l,r)]=query(l-1,r-1);
    if(!typ) return mp[make_pair(l,r)];
    else {
        int p=mp[make_pair(l,r)];
        if(p>mx+1) {
          //cout<<"qwq"<<endl;
            if(l==nl) {
            	for(int i=mx+1;i<p;i++) f[i]=1;
            	if(typ==2) f[p]=2;
			} else {
				for(int i=mx+1;i<p;i++) f[i]=2;
				if(typ==2) f[p]=1;
			}
            mx=p-1;
        }
        return p;
    }
}
int mid(int p) {return ((p>>1)+(p&1));}
int ef(int pos,int ql,int qr) {
  //cout<<"*"<<pos<<" "<<ql<<" "<<qr<<endl;
    if(pos==0) {
        int n=qr,nw=qr,fl=-1,res=qr;
        while(n!=1) {
            n=mid(n);
            nw=nw+n*fl;
            nw=max(ql,nw),nw=min(nw,qr);
            if(ask(1,nw,0)>0) fl=-1,res=nw;
            else fl=1;
        }
        return res;
    } else {
        int n=(qr-ql+1),nw=qr,fl=-1,res=0;
        if(qr>nl) {
            res=qr;
            while(n!=1) {
                n=mid(n);
                nw=nw+n*fl;
                if(ask(min(nw,nl),max(nw,nr),1)>pos) fl=-1,res=nw;
                else fl=1;
            }
        } else {
            res=ql,fl=1,nw=ql;
            while(n!=1) {
                n=mid(n);
                nw=nw+n*fl;
                nw=max(ql,nw),nw=min(nw,qr);
                if(ask(min(nw,nl),max(nw,nr),1)>pos) fl=1,res=nw;
                else fl=-1;
            }
        }
        return res;
    }
}
std::vector<int> perm(int n) {
    mx=nl=nr=0,h=1,t=0,mp.clear(),v.clear();
    mp[make_pair(1,n)]=n;
    for(int i=0;i<n;i++) vis[i]=f[i]=q[i]=0;
    ans[nl=nr=ef(0,1,n)]=0;
    for(int i=1;i<n;i++) {
        if(vis[i]) continue;
       //cout<<"Now"<<i<<" "<<nl<<" "<<nr<<" "<<f[i]<<endl;
        if(nl==1) {
            mx=n-1;
            for(int j=i;j<=mx;j++) f[j]=1;
        }
        if(nr==n) {
            mx=n-1;
            for(int j=i;j<=mx;j++) f[j]=2;
        }
        int k;
        if(i>mx) ask(nl,n,2);
       //cout<<"!"<<f[i]<<endl;
        if(f[i]==1) k=ef(i,nr+1,n);
        else k=ef(i,1,nl-1);
        ans[k]=i,vis[i]=1;
        if(k>nr) {for(int j=nr+1;j<k;j++) q[++t]=j;nr=k;}
        if(k<nl) {for(int j=k+1;j<=nl-1;j++) q[++t]=j;nl=k;}
        k=ask(nl,nr,0);
      //cout<<"%"<<k<<endl;
        if(k!=i) {for(int j=i+1;j<k;j++) ans[q[h++]]=j,vis[j]=1;}
    }
    for(int i=1;i<=n;i++) v.push_back(ans[i]);
    return v;
}
//int n;
//int main() {
//  for(int i=1;i<=10;i++) {
//      cnt=0;
//      cin>>n;
//      perm(n);
//      for(int i=0;i<n;i++) cout<<v[i]<<" ";
//      cout<<cnt<<endl;
//  }
//}
/*
0
6
1

*/

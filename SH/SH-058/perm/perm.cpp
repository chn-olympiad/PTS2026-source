#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int C,T;
long long X;
const int N=4e4;
vector<int> ans;
map<pair<int,int>,int> mp;
queue<int> q;
int p[N],used[N];
int a[N];
void init(int c, int t) {
    C=c;
    T=t;
    X=1;
    return;
}
vector<int> perm(int n) {
    memset(p,-1,sizeof(p));
    memset(used,0,sizeof(used));
    ans.clear();
    while(!q.empty()) q.pop();
    for(int i=1;i<=n;i++) {
        ans.push_back(0);
    }
    if(C>=1&&C<=3) {

        int l,r;
        for(int i=0;i<=n-1;) {
            if(i==0) {
                for(int j=0;j<=n-1;j++) {
                    int res=query(j,j);
                    if(res>i) {
                        p[j]=i;
                        used[i]=1;
                        l=j;
                        r=j;
                        i=res;
                        break;
                    }
                }
            }
            else {
                bool flag=0;
                for(int j=l-1;j>=0;j--) {
                    int res=query(j,r);
                    if(res>i) {
                        p[j]=i;
                        used[i]=1;
                        for(int j1=l-1;j1>j;j1--) q.push(j1);
                        l=j;
                        for(int i1=i+1;i1<res;i1++) {
                            int u=q.front();
                            q.pop();
                            p[u]=i1;
                            used[i1]=1;
                        }
                        i=res;
                        flag=1;
                        break;
                    }
                }
                if(flag==0) {
                    for(int j=r+1;j<=n-1;j++) {
                        int res=query(l,j);
                        if(res>i) {
                            p[j]=i;
                            used[i]=1;
                            for(int j1=r+1;j1<j;j1++) q.push(j1);
                            r=j;
                            for(int i1=i+1;i1<res;i1++) {
                                int u=q.front();
                                q.pop();
                                p[u]=i1;
                                used[i1]=1;
                            }
                            i=res;
                            break;
                        }
                    }
                }
            }
        }

    }
    else if(C==9||C==10) {

        a[0]=1;
        for(int i=1;i<=n-1;i++) {
            a[i]=query(0,i);
        }
        p[0]=0;
        used[0]=1;
        for(int i=1;i<=n-1;i++){
            if(a[i]>a[i-1]) {
                p[i]=a[i-1];
                used[a[i-1]]=1;
            }
        }

    }
    else if(C==13||C==14) {

        int l,r;
        for(int i=0;i<=n-1;) {
            if(i==0) {
                int ql=0,qr=n-1,mid;
                while(ql<qr) {
                    int mid=(ql+qr)>>1;
                    int res=query(ql,mid);
                    if(res==0) ql=mid+1;
                    else qr=mid;
                }
                l=ql;
                r=ql;
                i=1;
                p[ql]=0;
                used[0]=1;
            }
            else {
                X=(X*114514ll)%998244353ll;
                int opt=(int)(X/499122177ll);
                if(opt==0) {
                    int rres=query(0,r);
                    if(rres==i) opt=1;
                }
                else {
                    int rres=query(l,n-1);
                    if(rres==i) opt=0;
                }
                if(opt==0) {
                    int ql=0,qr=l-1,mid;
                    while(ql<qr) {
                        int mid=(ql+qr)>>1;
                        int res=query(mid+1,r);
                        if(res>i) ql=mid+1;
                        else qr=mid;
                    }
                    int res=query(ql,r);
                            p[ql]=i;
                            used[i]=1;
                            for(int j1=l-1;j1>ql;j1--) q.push(j1);
                            l=ql;
                            for(int i1=i+1;i1<res;i1++) {
                                int u=q.front();
                                q.pop();
                                p[u]=i1;
                                used[i1]=1;
                            }
                    i=res;
                }
                else {
                    int ql=r+1,qr=n-1,mid;
                    while(ql<qr) {
                        int mid=(ql+qr)>>1;
                        int res=query(l,mid);
                        if(res==i) ql=mid+1;
                        else qr=mid;
                    }
                    int res=query(l,ql);
                            p[ql]=i;
                            used[i]=1;
                            for(int j1=r+1;j1<ql;j1++) q.push(j1);
                            r=ql;
                            for(int i1=i+1;i1<res;i1++) {
                                int u=q.front();
                                q.pop();
                                p[u]=i1;
                                used[i1]=1;
                            }
                    i=res;
                }
            }
        }

    }
    else {

        int l,r;
        for(int i=0;i<=n-1;) {
            if(i==0) {
                int ql=0,qr=n-1,mid;
                while(ql<qr) {
                    int mid=(ql+qr)>>1;
                    int res;
                    if(mp.find(make_pair(ql,mid))==mp.end()) {
                        res=query(ql,mid);
                        mp[make_pair(ql,mid)]=res;
                    }
                    else res=mp[make_pair(ql,mid)];
                    if(res==0) ql=mid+1;
                    else qr=mid;
                }
                l=ql;
                r=ql;
                i=1;
                p[ql]=0;
                used[0]=1;
            }
            else {
                X=(X*114514ll)%998244353ll;
                int opt=(int)(X/499122177ll);
                int oo;
                int rres;
                if(opt==0) {
                    if(mp.find(make_pair(0,r))==mp.end()) {
                        rres=query(0,r);
                        mp[make_pair(0,r)]=rres;
                    }
                    else rres=mp[make_pair(0,r)];
                    if(rres==i) oo=1;
                    else oo=0;
                }
                else {
                    int rres;
                    if(mp.find(make_pair(l,n-1))==mp.end()) {
                        rres=query(l,n-1);
                        mp[make_pair(l,n-1)]=rres;
                    }
                    else rres=mp[make_pair(l,n-1)];
                    if(rres==i) oo=0;
                    else oo=1;
                }
                if(oo==0) {
                    for(int j=l-1;j>=0;j--) {
                        int res;
                        if(mp.find(make_pair(j,r))==mp.end()) {
                            res=query(j,r);
                            mp[make_pair(j,r)]=res;
                        }
                        else res=mp[make_pair(j,r)];
                        if(res>i) {
                            p[j]=i;
                            used[i]=1;
                            for(int j1=l-1;j1>j;j1--) q.push(j1);
                            l=j;
                            for(int i1=i+1;i1<res;i1++) {
                                int u=q.front();
                                q.pop();
                                p[u]=i1;
                                used[i1]=1;
                            }
                            i=res;
                            break;
                        }
                    }
                }
                else {
                    for(int j=r+1;j<=n-1;j++) {
                        int res;
                        if(mp.find(make_pair(l,j))==mp.end()) {
                            res=query(l,j);
                            mp[make_pair(l,j)]=res;
                        }
                        else res=mp[make_pair(l,j)];
                        if(res>i) {
                            p[j]=i;
                            used[i]=1;
                            for(int j1=r+1;j1<j;j1++) q.push(j1);
                            r=j;
                            for(int i1=i+1;i1<res;i1++) {
                                int u=q.front();
                                q.pop();
                                p[u]=i1;
                                used[i1]=1;
                            }
                            i=res;
                            break;
                        }
                    }
                }
            }
        }

    }

    int j=0;
    for(int i=0;i<=n-1;i++) {
        if(p[i]==-1) {
            while(used[j]==1) j++;
            ans[i]=j;
            used[j]=1;
        }
        else ans[i]=p[i];
    }
    return ans;
}
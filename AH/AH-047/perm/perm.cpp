#include "perm.h"
int nn, cc, v[30300], v2[30300], me, t[30300], f;
int sum;
int st[30300], siz;
int x[30300];
std::vector <int> ans;
int a[12][12], p0;
void init(int c, int t) {cc=c; return;}
void dfs(int x) {
    if(f) return;
    if(x==nn) {
        for(int i=0;i<nn;i++) {
            for(int j=0;j<nn;j++) v2[j]=0;
            me=0;
            for(int j=i;j<nn;j++) {
                v2[t[j]]=1;
                if(t[j]==me) while(v2[me]) me++;
                if(me!=a[i][j]) return;
            }
        }
        f=1;
        for(int i=0;i<nn;i++) ans[i]=t[i];
        return;
    }
    if(x==p0) t[x]=0, dfs(x+1);
    else {
        for(int i=1;i<nn;i++)
            if(!f&&!v[i]) v[i]=1, t[x]=i, dfs(x+1), v[i]=0;
    }
    return;
}
std::vector<int> perm(int n) {
    nn=n, f=0, ans.clear();
    for(int i=0;i<n;i++) ans.push_back(0);
    if(cc<=3) {
        for(int i=0;i<n;i++) {
            for(int j=i;j<n;j++) {
                a[i][j]=query(i, j);
                if(i==j&&a[i][j]==1) p0=i;
            }
        }
        dfs(0);
        return ans;
    }
    if(cc==9||cc==10) {
        for(int i=1;i<n;i++) x[i]=query(0, i);
        sum=1, siz=0;
        for(int i=1;i<n;i++) {
            st[siz++]=i;
            if(x[i]>sum) {
                for(int j=sum;j<x[i];j++) ans[st[--siz]]=j;
                sum=x[i];
            }
        }
        while(siz) ans[st[--siz]]=sum++;
    }
    return ans;
}

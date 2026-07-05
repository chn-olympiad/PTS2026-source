#include "perm.h"
//luminescence!!!!!!!!!!!!!!!
void init(int c, int t) {
    return;
}
const int N=100050;
int m,p[N],s[N],r[N];
int pre(int x){
    if(p[x]!=-1)return p[x];
    if(x>=m-1)return p[x]=0;
    return p[x]=query(x+1,m-1);
}
int suf(int x){
    if(s[x]!=-1)return s[x];
    if(x<=0)return s[x]=0;
    return s[x]=query(0,x-1);
}
std::vector<int> perm(int n) {
    using namespace std;
    for(int i=0;i<=n;i++)p[i]=s[i]=-1,r[i]=0;
    m=n;
    int pos=-1,mn=n;
    for(int i=0;i<n;i++){
        int t=pre(i);
        if(t==0){pos=i;
        for(int j=pos;j<n;j++)p[j]=0;
        for(int j=0;j<=pos;j++)s[j]=0;
        break;}
    }
    for(int i=n-1;i>pos;i--)int t=suf(i);
    vector<int>a(n);
    for(int i=0;i<pos;i++){
        if(i==0||p[i]!=p[i-1]){a[i]=p[i];}
    }
    a[pos]=0;
    for(int i=n-1;i>pos;i--){
        if(i==n-1||s[i]!=s[i+1]){a[i]=s[i];}
    }
    for(int i=0;i<n;i++)r[a[i]]=1;
    int lp=0,rp=n-1,ptr=n-1;
    while(1){
        if(lp==pos&&rp==pos)break;
        if(a[lp]){lp++;continue;}
        if(a[rp]){rp--;continue;}
        if(r[ptr]!=0){ptr--;continue;}
        if(s[rp]>p[lp])a[rp]=ptr,ptr--;
        else a[lp]=ptr,ptr--;
    }
    return a;
}

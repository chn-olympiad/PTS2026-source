#include<bits/stdc++.h>
#define int long long
using namespace std;
int read(){
    int x=0,f=1;char ch=getchar();
    while(ch>'9'||ch<'0') {if(ch=='-') f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9') {x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
    return x*f;
}
const int N=300;
int n,m,a[N],b[N];
vector<int> aaa;
bool check(int x){
    deque<int> dq(aaa.begin(),aaa.end());
    for(int i=0;i<n-m;i++) {
        int op=(x>>i)&1;
        if(op==1) {
            int x=dq.front();dq.pop_front();
            int y=dq.front();dq.pop_front();
            dq.push_back(x^y);
        }
        else {
            int x=dq.back();dq.pop_back();
            int y=dq.back();dq.pop_back();
            dq.push_front(x^y);
        }
    }
    for(int i=0;i<m;i++) if(dq[i]!=b[i+1]) return 0;
    return 1;
}
void baoli(){
    aaa.clear();
    for(int i=1;i<=n;i++) aaa.push_back(a[i]);
    int len=1<<(n-m+1),ans=-1;
    for(int i=0;i<len;i++) if(check(i)) {ans=i;break;}
    if(ans!=-1) {
        printf("Yes\n");
        for(int i=0;i<n-m;i++) if((ans>>i)&1) printf("1 ");else printf("2 ");
        printf("\n");
    }
    else printf("No\n");
}
void t1(){
    int sum=0;
    for(int i=1;i<=n;i++) sum^=a[i];
    if(sum==b[1]) {printf("Yes\n");for(int i=1;i<=n-m;i++) printf("1 ");printf("\n");}
    else printf("No\n");
}
int sa[N];
void t2(){
    for(int i=1;i<=n;i++) sa[i]=sa[i-1]^a[i];
    // if(sa[n]!=b[1]^b[2]) {printf("No\n");return ;}
    for(int l=1;l<=n;l++) for(int r=l+1;r<=n;r++) {
        int res=sa[l]^sa[r-1]^sa[n];
        if(res==b[1]) {
            int dd=r-n+1,d=l,le=r-l-1;
            printf("Yes\n");
            while(d!=1||dd!=0) {
                if(d>=2) {printf("1 ");d-=2,dd++;}
                else if(dd>=2) {printf("2 ");d++,dd-=2;}
            }
            while(le!=1) {printf("2 ");le--;}
            return ;
        }
        else if(res==b[2]) {
            int dd=r-n+1,d=l,le=r-l-1;
            printf("Yes\n");
            while(d!=0||dd!=1) {
                if(d>=2) {printf("1 ");d-=2,dd++;}
                else if(dd>=2) {printf("2 ");d++,dd-=2;}
            }
            while(le!=1) {printf("1 ");le--;}
            return ;
        }
    }
    printf("No\n");
}
signed main(){
    freopen("night.in" ,"r",stdin );
    freopen("night.out","w",stdout);
    int c=read(),T=read();
    while(T--) {
        n=read(),m=read();
        for(int i=1;i<=n;i++) a[i]=read();
        for(int i=1;i<=m;i++) b[i]=read();
        if(n-m<=15) baoli();
        else if(m==1) t1();
        else if(m==2) t2();
    }

    return 0;
}
/*

t2() gua le

*/
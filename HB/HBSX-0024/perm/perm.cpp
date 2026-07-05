#include "perm.h"
// for debug
// #include<cstdio>
// for debug
using namespace std;
int C;
void init(int c,int t){C=c;}
#define N 30004
int l,r,m,n_;
bool in[N];
int find1(int x){
    // puts("!1!");
    int L=0,R=l-1,M=0,tmp=-1,tmp2=-1;
    while(L<R){
        M=(L+R+1)>>1;
        if((tmp=query(M,r))>x) L=M,tmp2=tmp;
        else R=M-1;
    }
    if(L==0) tmp=query(L,r);
    else if(R==M-1) tmp=tmp2;
    for(int c=x;c<tmp;c++) in[c]=1;
    // printf("f1:%d %d %d %d\n",x,tmp,l,r);
    return L;
}
int find2(int x){
    // puts("!2!");
    int L=r+1,R=n_-1,M=0,tmp=-1,tmp2=-1;
    while(L<R){
        M=(L+R)>>1;
        if((tmp=query(l,M))>x) R=M,tmp2=tmp;
        else L=M+1;
    }
    if(R==n_-1) tmp=query(l,L);
    else if(L==M+1) tmp=tmp2;
    for(int c=x;c<tmp;c++) in[c]=1;
    // printf("f2:%d %d %d %d\n",x,tmp,l,r);
    return L;
}
int find3(int x){
    // puts("!1!");
    int tmp=0,tmp2=0,c;
    for(c=l-1;c>=0;c-=2) if((tmp=query(c,r))>x) break;
    if(c<0||(c<l-1&&(tmp2=query(c+1,r))>x)) c++,tmp=(tmp2==0?query(c,r):tmp2);
    for(int i=x;i<tmp;i++) in[i]=1;
    return c;
}
int find4(int x){
    // puts("!2!");
    int tmp=0,tmp2=0,c;
    for(c=r+1;c<n_;c+=2) if((tmp=query(l,c))>x) break;
    if(c==n_||(c>r+1&&(tmp2=query(l,c-1))>x)) c--,tmp=(tmp2==0?query(l,c):tmp2);
    for(int i=x;i<tmp;i++) in[i]=1;
    return c;
}
vector<int> perm(int n){
    n_=n;
    vector<int> v(n),a(n);
    for(int c=0;c<n;c++) v[c]=-1,in[c]=0;
    if(C==9||C==10) l=r=0,a[0]=0,v[0]=0;
    else{
        l=0,r=n-1;
        while(l<r){
            m=(l+r)>>1;
            if(query(l,m)>0) r=m;
            else l=m+1;
        }
        v[l]=0,a[0]=l;
    }
    for(int c=1;c<n;c++){
        if(in[c]){
            for(int i=l+1;i<r;i++){
                if(v[i]==-1){
                    v[i]=c,a[c]=i;
                    goto next;
                }
            }
            // for debug
            // puts("Error");
            goto next;
        }
        if(C==11||C==12||(C>=15)){
            if(l!=0&&(r==n-1||query(0,r)>c)) a[c]=find3(c),v[a[c]]=c;
            else a[c]=find4(c),v[a[c]]=c;
        }
        else{
            if(l!=0&&(r==n-1||query(0,r)>c)) a[c]=find1(c),v[a[c]]=c;
            else a[c]=find2(c),v[a[c]]=c;
        }
        next:;
        if(a[c]>r) r=a[c];
        else if(a[c]<l) l=a[c];
        //for debug
        // printf("for:%d %d %d\n",c,a[c],v[a[c]]);
    }
    /*for debug*/
    // for(int c=0;c<n;c++) printf("%d ",v[c]);puts("");
    /*for debug*/
    return v;
}

/*
08:41 好有意思，这场怎么是交互题大赛啊。
      看起来T1不是特别困难，但是为什么不在给选手的文件里放个实现复杂度优秀点的grader阿，怕选手受到启发吗。
      感觉看起来D2T1<D1T1，但是还没开始写代码，也许我假了。
08:55 至少我的nlogn做法不能拿到满分，那就是说，我假了应该是。
10:01 算是，过了两个大样例吧，但是大样例水完了，真的不能给选手一个跑得快一点的grader吗。
      我钦定我过了。
10:10 我是SB吧这东西貌似不二分均摊就是O(n)的，那不就是正解了吗。
      不过好像第一次找到0的是单log的，所以好像会稍微超出一点。
      不重要了，就这样吧，拿到什么分数都随便了。我就要写我的nlogn。
10:18 算了，还是写O(n)吧。
10:33 两个都写了，没事
*/
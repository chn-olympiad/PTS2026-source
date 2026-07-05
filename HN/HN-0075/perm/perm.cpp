#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
void init(int c, int t) {
    C=c,T=t;
    return;
}
const int N=3e4+5;
int a[N];
struct stu{
    int l,r;
    bool operator<(const stu &t)const{
        if(l==t.l) return r<t.r;
        return l<t.l;
    }
};
map<stu,int> mp;
int think(int l,int r){
    if(mp[(stu){l,r}]) return mp[(stu){l,r}];
    return mp[(stu){l,r}]=query(l,r);
}
vector<int> TB(int n){
    int i=0;
    while(1) {
        int res=think(i+1,n-1);
        a[i]=res;
        i++;
        if(res==0) break;
    }
    while(i<=n-1) {
        int res=think(0,i-1);
        a[i]=res;
        i++;
    }
    vector<int> q;
    for(int i=0;i<n;i++) q.push_back(a[i]);
    return q;
}
bool vis[N];
vector<int> TT(int n){
    for(int i=0;i<n;i++) think(0,i);
    for(int i=0;i<n;i++) think(i,n-1);
    for(int i=1;i<n;i++) if(think(0,i)!=think(0,i-1)) vis[a[i]=think(0,i-1)]=1;
    for(int i=0;i<n-1;i++) if(think(i+1,n-1)!=think(i,n-1)) vis[a[i]=think(i+1,n-1)]=1;
    int L=0,R=n-1,ze;
    if(C==9||C==10) ze=0;
    else while(L<=R) {
        int mid=(L+R)>>1;
        int res=think(mid,n-1);
        if(res) ze=mid,L=mid+1;
        else R=mid-1;
    }
    int nl=ze,nr=ze;//塞数
    int cnt=0;
    for(int i=0;i<n;i++) if(a[i]==-1) {
        while(vis[cnt]&&cnt<n-1) cnt++;
        a[i]=cnt++;
    }
    vector<int> q;
    for(int i=0;i<n;i++) q.push_back(a[i]);
    return q;
}
vector<int> perm(int n) {
    mp.clear();
    for(int i=0;i<n;i++) a[i]=-1;
    if(C==11||C==12) return TB(n);
    int cnt=0;
    // return TT(n);
    int L=0,R=n-1,ze;
    if(C==9||C==10) ze=0;
    else while(L<=R) {
        int mid=(L+R)>>1;
        int res=think(mid,R);
        if(res) ze=mid,L=mid+1;
        else R=mid-1;
    }
    L=ze,R=ze;
    a[ze]=0;
    int nl=ze,nr=ze;//塞数
    int last=1;//上一个mex
    while(L!=0||R!=n-1) {
        int l,r,now,tmp,res;
        res=think(0,R);
        if(res>last) {//左
            l=0,r=L-1,now=r;
            while(l<=r) {
                int mid=(l+r)>>1;
                res=think(mid,R);
                if(res>last) {
                    now=mid,tmp=res,l=mid+1;
                }
                else r=mid-1;
            }
            a[now]=++cnt;
            L=now,last=tmp;
        }
        else {//右
            l=R+1,r=n-1,now=l;
            while(l<=r) {
                int mid=(l+r)>>1;
                res=think(L,mid);
                if(res>last) {
                    now=mid,tmp=res,r=mid-1;
                }
                else l=mid+1;
            }
            a[now]=++cnt;
            R=now,last=tmp;
        }
        while(cnt<tmp-1) {
            while(nl>0&&a[nl-1]!=-1) nl--;
            while(nr<n-1&&a[nr+1]!=-1) nr++;
            if(nl>L) {nl--;a[nl]=++cnt;}
            else {nr++;a[nr]=++cnt;}
        }
    }
    vector<int> q;
    for(int i=0;i<n;i++) q.push_back(a[i]);
    return q;
}
/*

10:33 终于写完了T1
花了1hour才读懂题
不知道会不会假
题目出的还是跟其他相比还是很简单，再难一点我就写不出来了
第一次遇到写"xxx.h"的交互题，不知道要不要写freopen
但freopen是写在main()里的，因该不要写吧

10:45 突然看到了评分细则，发现自己的思路假到爆炸了
n*log_2n过不了
要n
赶紧优化
把
    // int ze;//ze 零的位置
    // for(ze=0;ze<n;ze++) if(query(ze,ze)) {a[ze]=0;break;}
    // int L=ze,R=ze;//当前区间
优化成二分找ze
测了一下，1000用了8996次,太多了

11：10
又用map压了一下次数,现在TA 1000用了1009次
懂了为什么(30000,30015]独一档
应该是n+log_2n

11：20
把测试数据加强了,1000用了1506次

11：25
又把测试数据加强了,TB 1000用了8004次，TB 100用了491次，回到起点了，看来map不好用来优化

TC可以稳过，TA拿二档，其它的会炸

12:26
打了TB，但1000用了2006次

12:33
调了一下TB，1000用了1008次

12:50
调了一下TB，1000用了1000次
TA 1000用了1000次

13:10
感觉离正解很近了
但时间不够了

口糊一下TT()

13:34
这一次就打了T1
现在感觉有2*n的做法，但真没时间了

把调试挪下来

    // printf("%d",ze);
    // printf("%d %d\n",L,R);
    // printf("1:%d %d\n",l,r);
    // printf("1:%d %d %d %d %d %d\n",l,r,mid,last,now,res);
    // printf("1:%d %d %d\n",l,r,now);
            // while(L>now+1) {
            //     L--;
            //     a[L]=++cnt;
            // }
    // printf("2:%d %d\n",l,r);
    // printf("2:%d %d %d\n",l,r,now);
            // while(R<now-1) {
            //     R++;
            //     a[R]=++cnt;
            // }
        // printf("")
    // for(int i=0;i<n;i++) printf("%d ",a[i]);printf("   :::\n");
    // for(int i=0;i<n;i++) printf("%d ",a[i]);printf("   :::\n");
    // while(cnt<n-1) {
    //     while(nl>0&&a[nl-1]!=-1) nl--;
    //     while(nr<n-1&&a[nr+1]!=-1) nr++;
    //     if(nl>L) {nl--;a[nl]=++cnt;}
    //     else {nr++;a[nr]=++cnt;}
    // }
    // printf("%d %d\n",nl,nr);
    // for(int i=0;i<n;i++) printf("%d ",a[i]);printf("\n");
    // for(int i=0;i<n;i++) {for(int j=0;j<=n;j++) {if(a[j]==i) break;if(j==n) printf("%d ",i);}}

TB
    // while(L>0&&R<n-1) {
    //     int les=think(L-1,R);
    //     int res=think(L,R+1);
    //     if(les>res) a[--L]=les-1;
    //     else a[++R]=res-1;
    // }
*/
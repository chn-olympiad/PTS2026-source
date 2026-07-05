#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4 + 5;
int a[N],b[N];
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> v;
    v.clear();
    for(int i=0;i<=n;++i){
        a[i]=0;
    }
    int st=0;
    if(n<=10){
        int g[150][150];
        for(int i=0;i<n;++i){
            for(int j=i;j<n;++j){
                g[i][j]=query(i,j);
            }
        }
        for(int i=0;i<n;++i){
            if(g[i][i]==1){
                st=i;
                break ;
            }
        }
        int x=st,y=st;
        for(int i=1;i<n;++i){
            if(g[x][y]>i){
                for(int j=x;j<=y;++j){
                    if(j==st){
                        continue ;
                    }
                    if(!a[j]){
                        a[j]=i;
                        break; 
                    }
                }
                continue ;
            }else{
                bool ff=0;
                for(int j=x-1;j>=0;--j){
                    if(g[j][y]>i){
                        x=j;
                        a[x]=i;
                        ff=1;
                        break ;
                    }
                }
                if(!ff){
                    for(int j=y+1;j<n;++j){
                        if(g[x][j]>i){
                            y=j;
                            a[y]=i;
                            break ;
                        }
                    }
                }
            }
            
        }
        for(int i=0;i<n;++i){
            v.push_back(a[i]);
        }
        return v;
    }
    if(n<=100){
        int l=0,r=n-1;
        while(l<=r){
            int mid=(l+r)>>1;
            int x=query(0,mid);
            if(x){
                r=mid-1;
            }else{
                l=mid+1;
            }
        }
        st=r+1;
        int g[150][150];
        for(int i=0;i<n;++i){
            for(int j=i+2;j<n;++j){
                g[i][j]=query(i,j);
            }
        }
        for(int i=0;i<n;++i){
            if(g[i][i]==1){
                st=i;
                break ;
            }
        }
        if(st){
            g[st-1][st]=query(st-1,st);
        }
        if(st<n-1){
            g[st][st+1]=query(st,st+1);
        }
        int x=st,y=st;
        for(int i=1;i<n;++i){
            if(g[x][y]>i){
                for(int j=x;j<=y;++j){
                    if(j==st){
                        continue ;
                    }
                    if(!a[j]){
                        a[j]=i;
                        break; 
                    }
                }
                continue ;
            }else{
                bool ff=0;
                for(int j=x-1;j>=0;--j){
                    if(g[j][y]>i){
                        x=j;
                        a[x]=i;
                        ff=1;
                        break ;
                    }
                }
                if(!ff){
                    for(int j=y+1;j<n;++j){
                        if(g[x][j]>i){
                            y=j;
                            a[y]=i;
                            break ;
                        }
                    }
                }
            }
            
        }
        for(int i=0;i<n;++i){
            v.push_back(a[i]);
        }
        return v;
    }
    int pre[30005],nxt[30005],aa[N];
    if(query(0,0)){
        for(int i=0;i<=n;++i){
            pre[i]=nxt[i]=0;
        }
        for(int i=1;i<n;++i){
            aa[i]=query(0,i);
        }
        for(int i=0;i<=n-1;++i){
            nxt[i]=i+1;
            pre[i]=i-1;
        }
        int lst=1;
        for(int i=1;i<n;++i){
            if(aa[i]!=lst){
                int cur=i;
                for(int j=1;j<=aa[i]-lst;++j){
                    a[cur]=lst+j-1;
                    cur=pre[cur];
                }
                lst=aa[i];
                pre[i+1]=cur;
            }
        }
        v.push_back(0);
        for(int i=1;i<n;++i){
            v.push_back(a[i]);
        }
        return v;
    }
    int l=0,r=n-1;
    while(l<=r){
        int mid=l+r>>1;
        if(query(0,mid)){
            r=mid-1;
        }else{
            l=mid+1;
        }
    }
    st=r+1;
    int x=st,y=st;
    for(int i=1;i<n;++i){
        if(x==0){
            y++;
            a[y]=i;
            continue ;
        }
        if(y==n-1){
            x--;
            a[x]=i;
            continue ;
        }
        if(query(x-1,y)==i+1){
            x--;
            a[x]=i;
        }else{
            y++;
            a[y]=i;
        }
    }
    v.push_back(0);
    for(int i=1;i<n;++i){
        v.push_back(a[i]);
    }
    return v;
}
/*
0 1
6
0 1 2 3 4 5
shen mi jiao hu ti , wo zhi qian mei lian guo (wo mei lian , you neng zen) , hua le 3.5h cai xue hui how jiao hu
ye shi mei mei AFO le , gun hui qu whk le .
bei LJN wei sui 2 days , mei ci qu wc dou yao gen zhe wo , ran hou dui wo tang xiao .
day1 yan su dao bi , day2 ti mian cha dian mei du dong , hai you shei bi wo cai ? QAQ
bu de bu shuo , tetris zhen hao wan , yi hou hai you de hua yi ding hui zai wan de.
day1+2 69pts ? 138/2 
bu shi ge men , yao bu yao xie freopen ? 
zhe T1 gei de you dian duo a , hao xiang bu zhi 69 le .
wei shen me yao jia shi ?
wo gen AI xia wu zi qi yi jing 10/0 le ,ni ye lai shi shi ba
wo qu , wen bu dao yao bu yao xie freopen .
*/
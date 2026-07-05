#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define qwq Ff472130
#define ll long long
#define f(i,l,r) for (int i=l;i<=r;i++)
#define F(i,r,l) for (int i=r;i>=l;i--)
const int N=2e5+10;
const int inf=1e9+10;

//inline int query(int l,int r) {
//    printf("ask:%d %d\n",l,r);
//    int x;
//    cin>>x;
//    return x;
//}

int p[N],vis[N];
inline vector<int> solve_9(int n) {
    int now=1;
    p[0]=0;
    f(i,1,n-1) {
        int x=query(0,i);
        if (x==now) continue;
        p[i]=now;vis[now]=1;now=x;
    }
    now=1;
    f(i,1,n-1) {
        if (p[i]) continue;
        while (vis[now]) now++;
        p[i]=now;vis[now]=1;
    }
    vector<int> ret;
    f(i,0,n-1) ret.push_back(p[i]);
    f(i,0,n) vis[i]=p[i]=0;
    return ret;
}

unordered_map<int,int> mp[N];
inline int ask(int l,int r,int n) {
    if (l==0&&r==n-1) return n;
    if (mp[l].count(r)) return mp[l][r];
    return mp[l][r]=query(l,r);
}

inline vector<int> solve(int n) {
    int l=0,r=n-1,res1=-1,res2=-1;
    while (l<=r) {
        int mid=l+r>>1;
        int x=ask(0,mid,n);
        if (!x) l=mid+1;
        else r=mid-1,res1=mid,res2=x;
    }
    p[res1]=0;
    int L=res1,R=res1,now=1;
    int num=1;
    vector<int> tmp;
    while (now!=n) {
        int flag=0;
        if (L==0) flag=1;
        else {
            int x=ask(0,R,n);
            if (x==now) flag=1;
        }
        if (flag) {
            R++;
            tmp.push_back(R);
            while (1) {
                int x=ask(L,R,n);
                if (x!=now) {
                    p[R]=now;
                    vis[now]=1;
                    while (num<x) {
                        while (vis[num]) num++;
                        if (num>=x) break;
                        int pos=tmp.back();
                        tmp.pop_back();
                        if (p[pos]||pos==res1) continue;
                        p[pos]=num;
                        vis[num]=1;
                    }
                    now=x;
                    break;
                }
                R++;
                tmp.push_back(R);
            }
        }
        else {
            L--;
            tmp.push_back(L);
            while (1) {
                int x=ask(L,R,n);
                if (x!=now) {
                    p[L]=now;
                    vis[now]=1;
                    while (num<x) {
                        while (vis[num]) num++;
                        if (num>=x) break;
                        int pos=tmp.back();
                        tmp.pop_back();
                        if (p[pos]||pos==res1) continue;
                        p[pos]=num;
                        vis[num]=1;
                    }
                    now=x;
                    break;
                }
                L--;
                tmp.push_back(L);
            }
        }
    }
    vector<int> ret;
    f(i,0,n-1) ret.push_back(p[i]);
    f(i,0,n) {
        vis[i]=p[i]=0;
        mp[i].clear();
    }
    return ret;
}

int C;
std::vector<int> perm(int n) {
    if (C==9||C==10) return solve_9(n);
    return solve(n);
}

void init(int c, int t) {C=c;}
//
//int main() {
//    while (1) {
//        vector<int> res=perm(5);
//        for (int x:res) printf("%d ",x);
//        putchar(10);
//    }
//    return 0;
//}

/*
jiaohuti haowan
gan jue hao nan T-T
*/


/*
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define qwq Ff472130
#define ll long long
#define f(i,l,r) for (int i=l;i<=r;i++)
#define F(i,r,l) for (int i=r;i>=l;i--)
const int N=2e5+10;
const int inf=1e9+10;

//inline int query(int l,int r) {
//    printf("ask:%d %d\n",l,r);
//    int x;
//    cin>>x;
//    return x;
//}

int p[N],vis[N];
inline vector<int> solve_9(int n) {
    int now=1;
    p[0]=0;
    f(i,1,n-1) {
        int x=query(0,i);
        if (x==now) continue;
        p[i]=now;vis[now]=1;now=x;
    }
    now=1;
    f(i,1,n-1) {
        if (p[i]) continue;
        while (vis[now]) now++;
        p[i]=now;vis[now]=1;
    }
    vector<int> ret;
    f(i,0,n-1) ret.push_back(p[i]);
    f(i,0,n) vis[i]=p[i]=0;
    return ret;
}

unordered_map<int,int> mp[N];
inline int ask(int l,int r) {
    return query(l,r);
    if (mp[l].count(r)) return mp[l][r];
    return mp[l][r]=query(l,r);
}

inline vector<int> solve(int n) {
    int l=0,r=n-1,res1=-1,res2=-1;
    while (l<=r) {
        int mid=l+r>>1;
        int x=ask(0,mid);
        if (!x) l=mid+1;
        else r=mid-1,res1=mid,res2=x;
    }
    p[res1]=0;
    int L=-1,R=-1,now=1;
    if (res2!=1) {
        L=res1-1,R=res1;
        while (1) {
            int x=ask(L,R);
            now=x;
            if (x!=1) break;
            L--;
        }
        p[L]=1;
    }
    else {
        L=res1,R=res1+1;
        while (1) {
            int x=ask(L,R);
            now=x;
            if (x!=1) break;
            R++;
        }
        p[R]=1;
    }
    while (now!=n) {
        vis[now]=1;
        int flag=0;
        if (L==0) flag=1;
        else {
            int x=ask(0,R);
            if (x==now) flag=1;
        }
        if (flag) {
            R++;
            while (1) {
                int x=ask(L,R);
                if (x!=now) {
                    p[R]=now;
                    now=x;
                    break;
                }
                R++;
            }
        }
        else {
            L--;
            while (1) {
                int x=ask(L,R);
                if (x!=now) {
                    p[L]=now;
                    now=x;
                    break;
                }
                L--;
            }
        }
    }
    vector<int> ret;
    f(i,0,n-1) ret.push_back(p[i]);
    f(i,0,n) {
        vis[i]=p[i]=0;
        mp[i].clear();
    }
    return ret;
}

int C;
std::vector<int> perm(int n) {
    return solve(n);
    if (C==9||C==10) return solve_9(n);
}

void init(int c, int t) {C=c;}

//int main() {
//    while (1) {
//        vector<int> res=perm(5);
//        for (int x:res) printf("%d ",x);
//        putchar(10);
//    }
//    return 0;
//}
*/

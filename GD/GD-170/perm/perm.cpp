#include<algorithm>
#include<stdio.h>
#include<queue>
#define N 30005
#include "perm.h"
#define ll long long

using namespace std;

ll rd() {
	char c=getchar(); ll x=0, y=1;
	while(!(c >= '0' && c <= '9' || c == '-')) c=getchar();
	if(c == '-') y=-1, c=getchar();
	while(c >= '0' && c <= '9') x=x*10+c-'0';
	return x*y;
}

int C, T;
void init(int c, int t) {
    C=c, T=t;
}

int js0[N], bj0[N];
int js1[N], bj1[N];
int bj[N], cur[N];
vector<int> perm(int n) {
    int now=0;
    vector<int> a;
    while(!a.empty()) a.pop_back();
    for(int i=0; i<n; i++) {
       a.push_back(0), js0[i]=0, bj0[i]=0, bj[i]=0; 
       js1[i]=0, bj1[i]=0;
    } 

    for(int i=n-1; i>=0; i--) {
        js0[i]=query(0, i), bj0[i]=1;
        if(js0[i] == 0) {now=i+1; break;}
    }
    // printf("%d\n", now);
    a[now]=0;
    int L=now, R=now, des=js0[now];
    for(int i=now+1; i<n; i++) {
        int st=i+1;
        int x=0;
        if(st < n) {
            if(bj0[st]) x=js0[st];
            else x=query(0, st); 
            bj0[st]=1, js0[st]=x;    
            if(x == des) {
                i=i+1; continue;
            }
        }
        if(bj0[i]) x=js0[i];
        else x=query(0, i); 
        if(x != des) {
            a[i]=des, des=x; bj[a[i]]=1, cur[a[i]]=i;
        }
    }
    des=query(now, n-1);
    for(int i=now-1; i>=0; i--) {
        int st=i-1;
        int x=0;
        if(st >= 0) {
            if(bj1[st]) x=js1[st];
            else x=query(st, n-1); 
            bj1[st]=1, js1[st]=x;    
            if(x == des) {
                i=i-1; continue;
            }
        }
        if(bj1[i]) x=js1[i];
        else x=query(i, n-1); 
        if(x != des) {
            a[i]=des, des=x; bj[a[i]]=1, cur[a[i]]=i;
        }
    }
    queue<int> que;
    for(int i=1; i<n; i++) {
        if(bj[i]) {
            while(L > cur[i]+1) L--, que.push(L);
            while(R < cur[i]-1) R++, que.push(R); 
            L=min(L, cur[i]), R=max(R, cur[i]);
        }
        else {
            a[que.front()]=i;
            que.pop();
        }
    }
    return a;
}


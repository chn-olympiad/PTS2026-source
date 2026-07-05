#include "perm.h"
#include<bits/stdc++.h>

#define fr(i,l,r) for(int i=(l);i<=(r);i++)
#define fo(i,l,r) for(int i=(l);i<(r);i++)
#define fd(i,r,l) for(int i=(r);i>=(l);i--)

#define LL long long
#define uLL unsigned LL

#define VI vector<int>
#define pub push_back
#define pob pop_back

#define PI pair<int,int>
#define fir first
#define sec second

using namespace std;

void init(int c,int t){
    return;
}

const int N=3e4+5;

int t,L,R,now,tg;
int he[N],ta[N];

int pr[N],sf[N],fa[N];
int father(int x){return fa[x]==x?x:fa[x]=father(fa[x]);}
void link(int x,int y){
	x=father(x);y=father(y);
	pr[x]=min(pr[x],pr[y]);
	sf[x]=max(sf[x],sf[y]);
	fa[y]=x;
	return;
}

VI perm(int n){
	
	VI a;a.resize(n);
	fr(i,0,n-1){
		a[i]=-1;
		pr[i]=sf[i]=fa[i]=i;
	}
	
	he[0]=ta[n-1]=n;
	fr(i,1,n-1){
		he[i]=query(i,n-1);
		if(he[i]==0){
			t=i-1;break;
		}
	}
	fr(i,t,n-2){
		ta[i]=query(0,i);
	}
	
	a[t]=0;
	
	L=R=t;now=1;
	while(L>0||R<n-1){
		tg=min(he[L],ta[R]);
		
		for(int i=sf[father(L)]+1;i<=R;i=sf[father(i)]+1){
			if(now==tg)break;
			a[i]=now;
			link(i-1,i);
			now++;
		}
		now++;
		
		if(ta[R]!=tg){
			t=L-1;
			while(he[t]==tg)t--;
			a[t]=tg;link(L-1,L);
			L=t;
		}
		else{
			t=R+1;
			while(ta[t]==tg)t++;
			a[t]=tg;link(t-1,t);
			R=t;
		}
	}
	
	fr(i,L,R){
		if(now==n)break;
		if(a[i]==-1){
			a[i]=now;
			now++;
		}
	}
	
	return a;
}

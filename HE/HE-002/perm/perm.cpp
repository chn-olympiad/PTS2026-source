#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
#define lep(a,b,c) for(int a=(b);a<=(c);a++)
using namespace std;
const int N=4e4;
mt19937 rd(time(0));
bool MB_1;

int cid,T,n;

void init(int c, int t) {
	cid=c,T=t;
    return;
}

map<pair<int,int > ,int > mp;

inline int qry(int l,int r) {
	if(mp.find({l,r})!=mp.end()) return mp[{l,r}];
	if(l<0||r>n-1||l>r) return -1;
	return mp[{l,r}]=query(l,r);
}

int get_ze() {
	int l=0,r=n-1,tmp=0;
	while(l<=r) {
		int mid=(l+r)>>1;
		if(qry(0,mid)!=0) r=mid-1,tmp=mid;
		else l=mid+1;
	}
	return tmp;
}

int fx[N];bitset<N > vs; 
set<int > pos;

inline int get_pos(int x) {
//	if(!pos.size()) exit(0);
	auto it=pos.lower_bound(x);
//	if(it==pos.end()) { cout<<"WA";exit(0); }
	int k=(*it);pos.erase(it);
	return k;
}


vector<int> perm(int NN) {
	n=NN;
	lep(i,0,n) fx[i]=-1;
	pos.clear();vs.reset();mp.clear();
	lep(i,0,n-1) pos.insert(i);
	
	vector<int > A;
	lep(i,1,n) A.push_back(0); 
	if(cid<=8||cid>=13) {
		int tmp=get_ze();
		A[tmp]=0;pos.erase(tmp);
		int L=tmp,R=tmp;
		lep(i,1,n-1) if(!vs[i]) {
			if(fx[i]==-1) {
				bool fg[2];int op=0;
				fg[0]=(L>0),fg[1]=(R<n-1);
				if(!fg[0]) op=1;
				else if(!fg[1]) op=0;
				else op=rd()%2;
				if(op==0) {
					int x=qry(0,R);
					fx[x]=1;
					lep(j,i,x-1) fx[j]=0;
				}
				else {
					int x=qry(L,n-1);
					fx[x]=0;
					lep(j,i,x-1) fx[j]=1;
				}
			}
			if(fx[i]==0) {
				while(qry(L-1,R)<=i) L--;
				L--,A[L]=i,pos.erase(L);
				int x=qry(L,R);
				lep(j,i+1,x-1) A[get_pos(L)]=j,vs[j]=1;
			}
			else {
				while(qry(L,R+1)<=i) R++;
				R++,A[R]=i;
				pos.erase(R);
				int x=qry(L,R);
				lep(j,i+1,x-1) {
					A[get_pos(L)]=j,
					vs[j]=1;
				}
			}
		}
	}
	else if(cid<=10) {
		int tmp=0;
		A[tmp]=0;pos.erase(tmp);
		int L=tmp,R=tmp;
		lep(i,1,n-1) if(!vs[i]) {
			fx[i]=1; 
			while(qry(L,R+1)<=i) R++;
			R++,A[R]=i;
			pos.erase(R);
			int x=qry(L,R);
			lep(j,i+1,x-1) {
				A[get_pos(L)]=j,
				vs[j]=1;
			}
		}
	}
	else if(cid<=12) {
		int tmp=get_ze();
		A[tmp]=0;pos.erase(tmp);
		int L=tmp,R=tmp;
		lep(i,1,n-1) if(!vs[i]) {
			if(L>0) {
				int x=qry(L-1,R);
				if(x==i+1) L--,A[L]=i;
				else R++,A[R]=i;
			}
			else {
				int x=qry(L,R+1);
				if(x==i+1) R++,A[R]=i;
				else L--,A[L]=i;
			}
		}
	}
    return A;
}

bool MB_2;


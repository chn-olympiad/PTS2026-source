#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c;
void init(int c, int t) {
	::c=c;
    return;
}
vector<int> solveB(int n){
	vector<int> res(n,-1);
	res[0]=query(1,n-1);
	for(int i=1;i+1<n;i++){
		int tmp=query(i+1,n-1);
//		cerr << "i=" << i << ", tmp=" << tmp << ".\n";
		if(tmp!=res[i-1]){
			res[i]=tmp;
		} else{
			break;
		}
	}
	if(res[n-1]==-1){
//		cout << "reversed.\n";
		res[n-1]=query(0,n-2);
		int i;
		for(i=n-2;i-1>=0 && res[i-1]==-1;i--){
			int tmp=query(0,i-1);
//			cerr << "i=" << i << ", tmp=" << tmp << ".\n";
			if(tmp!=res[i+1]){
				res[i]=tmp;
			} else{
				break;
			}
		}
		res[i]=0;
		int tmp=0;
		for(int j=0;j<n;j++){
			tmp^=res[j]^j;
		}
		res[i]=tmp;
	}
//	cout << "return: {";
//	for(auto &sth:res){
//		cout << sth << ',';
//	}
//	cout << "}.\n";
	return res;
	
}
vector<int> solveA(int n){
//	cerr << "enter.\n";
	vector<int> res(n,-1);
	static bitset<30005> vis;
	vis.reset();
	res[0]=0;
	vis[0]=true;
	int mex=1;
	for(int i=1;i<n;i++){
		int tmp=query(0,i);
		if(tmp!=mex){
			res[i]=mex;
			vis[mex]=true;
			mex=tmp;
		}
	}
	mex=0;
//	cout << "clear.\n";
	for(int i=1;i<n;i++){
		if(res[i]==-1){
			while(vis[mex])	++mex;
			res[i]=mex;
			vis[mex]=true;
		}
	}
//	cout << "return.\n";
	return res;
}
vector<int> solve1(int n){
	vector<vector<int>> dat(n,vector<int>(n,0));
	bool vis[21];
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			dat[i][j]=query(i,j);
		}
	}
	vector<int> res(n);
	for(int i=0;i<n;i++){
		res[i]=i;
	}
	do{
		bool flag=true;
		for(int i=0;i<n;i++){
			memset(vis,0,sizeof(vis));
			int mexx=0;
			for(int j=i;j<n;j++){
				vis[res[j]]=true;
				while(vis[mexx])	++mexx;
				if(mexx!=dat[i][j]){
					flag=false;
					goto ed;
				}
			}
		}
		if(flag)	return res;
		ed:;
	} while(next_permutation(res.begin(),res.end()));
	return res;
}
vector<int> solve(int n){
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)>>1;
		if(query(0,mid)==0){
			l=mid+1;
		} else{
			r=mid;
		}
	}
	vector<int> res(n,-1),dir(n,-1);
	res[l]=0;
	static bitset<30005> vis;
	vis.reset();
	int ll=l,rr=l;
	int las=1,pos=l;
	while(!(ll==0 && rr==n-1)){
//		cerr << "ll=" << ll << ", rr=" << rr << ".\n";
		int tl=0,tr=ll-1;
		while(tl<tr){
			int mid=(tl+tr+1)>>1;
			int tmp=query(mid,rr);
			if(tmp==las){
				tr=mid-1;
			} else{
				tl=mid;
			}
		}
		
		int tmp=query(tl,rr);
//		cout << "tl=" << tl << ", tr=" << tr << ", tmp=" << tmp << ", las=" << las << ".\n";
		if(tmp!=las){
			res[tl]=las;
			las=tmp;
			dir[pos]=tl;
			pos=tl;
			ll=tl;
			continue;
		}
		tl=rr+1,tr=n-1;
		while(tl<tr){
			int mid=(tl+tr)>>1;
			int tmp=query(ll,mid);
			if(tmp==las){
				tl=mid+1;
			} else{
				tr=mid;
			}
		}
		tmp=query(ll,tr);
//		cout << "tl=" << tl << ", tr=" << tr << ", tmp=" << tmp << ", las=" << las << ".\n";
		res[tr]=las;
		las=tmp;
		dir[pos]=tr;
		pos=tr;
		rr=tr;
	}
	for(int i=0;i<n;i++){
		if(res[i]!=-1)	vis[res[i]]=true;
	}
	int mexx=0;
	pos=l;
	while(mexx<n){
		int nxt=dir[pos];
		if(nxt==-1)	break;
		if(nxt<pos){
			for(int i=pos;i>=nxt;i--){
				if(res[i]!=-1)	continue;
				while(vis[mexx])	++mexx;
				vis[res[i]=mexx]=true;
			}
		} else{
			for(int i=pos;i<=nxt;i++){
				if(res[i]!=-1)	continue;
				while(vis[mexx])	++mexx;
				vis[res[i]=mexx]=true;
			}
		}
		pos=nxt;
	}
	for(int i=0;i<n;i++){
		if(res[i]!=-1)	continue;
		while(vis[mexx])	++mexx;
		vis[res[i]=mexx]=true;
	}
//	cerr << "return: {";
//	for(auto &sth:res){
//		cerr << sth << ',';
//	}
//	cerr << "}.\n";
	return res;
}
vector<int> perm(int n) {
	if(c==11 || c==12){
		//性质B
		return solveB(n); 
	} else if(c==9 || c==10){
		//性质A 
		return solveA(n);
	} else if(c<=3){
		return solve1(n);
	} else{
		return solve(n);
	}
	return {1,1,4,5,1,4};
}
/*
妙妙结论题？

query(1,n-1)可以拿到a[1]
query(2,n-1)可以拿到min(a[1],a[2])，如果a[2]<a[1]就能拿到a[2]
会性质B比会暴力早是什么鬼……

 考虑p0=0的情况，显然只用问query(0,i) ，那么只用考虑分段，然后同段的数是连续的直接塞即可。
 会性质A了？
 
 先询问前缀拿到0的位置，然后从0为l开始问 ，0为r开始问 
*/

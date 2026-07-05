#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
//namespace grader {
//    int n, m;
//    vector<int> p;
//    int ask(vector<int> w) {
//        vector<int> s(n);
//        for (int x: w) s[x] = 1;
//        for (int i = 0; i < n; i++)
//            if (!s[i])
//                return i;
//        return n;
//    }
//    int query(int l, int r) {
////    	cout<<"q:"<<l<<" "<<r<<endl;
//        if (l < 0 or r > n - 1 or l > r) {
//            cout << "Invalid operation." << std::endl;
//            exit(0);
//        }
//        m++;
//        return ask(vector<int>(p.begin() + l, p.begin() + r + 1));
//    }
//}
int query (int l, int r);
int tag;
map<pair<int,int>,int> mapp;
vector<int> ans;
int fa[30050];
int find(int x){
	if(fa[x]==x) return x;
	return fa[x]=find(fa[x]);
}
void init(int c,int t){
	tag=c;
}
inline int Query(int l,int r){
	if(mapp[{l,r}]) return mapp[{l,r}]-1;
	int res=query(l,r);
	mapp[{l,r}]=res+1;
	return res;
}
pair<int,int> dfs1(int ll,int rr,int L,int R,int pt,int now){
//	cout<<"D1 "<<ll<<" "<<rr<<" "<<L<<' '<<R<<" "<<pt<<" "<<now<<endl;
	if(ll==rr){
		ans[ll]=now+1;
		fa[ll]=ll+1;
		int idx=now+2,ver=find(rr+1);
		while(ver<R){
			if(idx>pt) break;
//			cout<<ver<<" "<<idx<<endl;
			ans[ver]=idx++;
			fa[ver]=ver+1;
			ver=find(ver+1);
		}
		return {ll,pt};
	}
	int mid=(ll+rr+1)>>1;
	int res=Query(mid,R)-1;
	if(res>now){
		auto tmp=dfs1(mid,rr,L,R,res,now);
		now=tmp.second;
		if(pt>now){
			auto tmp=dfs1(ll,mid-1,L,R,pt,now);
			return {tmp.first,tmp.second};
		}
		else return {tmp.first,tmp.second};
	}
	else return dfs1(ll,mid-1,L,R,pt,now);
}
pair<int,int> dfs2(int ll,int rr,int L,int R,int pt,int now){
//	cout<<"D2 "<<ll<<" "<<rr<<" "<<L<<' '<<R<<" "<<pt<<" "<<now<<endl;
	if(ll==rr){
		ans[ll]=now+1;
		fa[ll]=ll+1;
		int idx=now+2,ver=find(L+1);
		while(ver<ll){
			if(idx>pt) break;
//			cout<<ver<<" "<<idx<<endl;
			ans[ver]=idx++;
			fa[ver]=ver+1;
			ver=find(ver+1);
		}
		return {ll,pt};
	}
	int mid=(ll+rr)>>1;
	int res=Query(L,mid)-1;
	if(res>now){
		auto tmp=dfs2(ll,mid,L,R,res,now);
		now=tmp.second;
		if(pt>now){
			auto tmp=dfs2(mid+1,rr,L,R,pt,now);
			return {tmp.first,tmp.second};
		}
		else return {tmp.first,tmp.second};
	}
	else return dfs2(mid+1,rr,L,R,pt,now);
}
vector<int> perm(int n){
	mapp.clear();
	mapp[{0,n-1}]=n+1;
	int l=0,r=n-1,res,wo=0;
	ans.clear();
	for(int i=1;i<=n;i++){
		ans.emplace_back(-1);
		fa[i-1]=i-1;
	}
	fa[n]=n;
	if(tag<9 || tag>10){
		while(l<r){
			int mid=(l+r)>>1;
			res=Query(l,mid);
			if(res!=0) r=mid;
			else l=mid+1;
		}
	}
	wo=l;
//	cout<<wo<<endl;
	ans[wo]=0;
	fa[wo]=wo+1;
	int L=wo,R=wo;
	int to,pt;
	if(mapp[{0,R}]!=0){
		if(Query(0,R)==1) to=1;
		else to=0;
	}
	else if(mapp[{L,n-1}]!=0){
		if(Query(L,n-1)==2) to=0;
		else to=1;
	}
	else{
		res=Query(0,R);
		if(res==1) to=1;
		else to=0;
	}
	int now=0;
	while(L!=0 || R!=n-1){
		if(to==0) pt=Query(0,R)-1;
		else pt=Query(L,n-1)-1;
		if(to==0){
			auto tmp=dfs1(0,L-1,L,R,pt,now);
			L=tmp.first;
			now=tmp.second;
		}
		else{
			auto tmp=dfs2(R+1,n-1,L,R,pt,now);
			R=tmp.first;
			now=tmp.second;
		}
		to^=1;
	}
//	int idx=now,ver=find(0);
//	while(ver<n){
//		ans[ver]=idx++;
//		fa[ver]=ver+1;
//		ver=find(ver+1);
//	}
	return ans;
}
//int main(){
//	srand(time(0));
//	mt19937 rnd(rand());
//	int C,T,n,m=0;
//	cin>>C>>T;
//	init(C,T);
//	while(T--){
//		cin>>n;
//		grader::n=n;
//		grader::m=0;
//		vector<int> p;
//		for(int i=1;i<=n;i++){
//			int x;
//			cin>>x;
//			p.push_back(x);
//		}
//		grader::p=p;
//		auto q=perm(n);
////		cout<<"HAHA\n";
//		if (static_cast<int>(q.size()) != n) {
//            std::cout << "Invalid operation." << std::endl;
//            return 0;
//        }
////        for(auto j:q) cout<<j<<" ";
////        cout<<endl;
//        std::vector<int> f(n);
//        for (int j = 0; j < n; j++) {
//            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                std::cout << "Wrong answer." << std::endl;
//                return 0;
//            }
//            f[q[j]] = 1;
//        }
//        for (int l = 0; l < n; l++)
//            for (int r = l + 1; r < n; r++) {
//                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                if (resp != resq) {
//                    std::cout << "Wrong answer." << std::endl;
//                    return 0;
//                }
//            }
////        cout<<grader::m<<endl;
//        m = std::max(m, grader::m);
//	}
//	cout << "Correct.\n" << m << std::endl;
//}

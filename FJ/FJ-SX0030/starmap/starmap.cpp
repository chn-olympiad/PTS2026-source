#include "starmap.h" //12pts
#include<bits/stdc++.h>
using namespace std;
const int N=505;
vector<int>S,nS;
vector<vector<int> >fans;
int vi[N],d[N];
struct Bitset {
	std::vector<uint64_t> b;
	Bitset(int n) {b.resize((n + 63) >> 6);}
	void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
	void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
	int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
	void operator^=(const Bitset &B) {
		for (size_t i = 0; i < b.size(); i++)
			b[i] ^= B.b[i];
	}
	int count() {
		int r = 0;
		for (size_t i = 0; i < b.size(); i++)
			r += __builtin_popcountll(b[i]);
		return r;
	}
};
std::vector<Bitset> B;
void init(int c, int t) {
    return;
}
void inv(int n,int k,const std::vector<int> &s) {
	Bitset F(n);
	for (int i = 0; i < k; i++) {
		F.set(s[i] - 1);
	}
	for (int i = 0; i < n; i++)
		if (F.ask(i)) {
			F.reset(i);
			B[i] ^= F;
		}
	fans.push_back(s);
	return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    B.assign(n, n);
    fans.clear();
    for(int i=0;i<m;i++){
		B[u[i]-1].set(v[i]-1);
	}
	for(int i=1;i<=n;i++){
		vi[i]=0;
	}
	for(int i=n;i>=k;i--){
		if(i==k){
			int tot=0;
			for(int j=1;j<=n;j++){
				for(int l=j+1;l<=n;l++){
					if(vi[j]==0&&vi[l]==0&&B[j-1].ask(l-1)){
						tot++;
					}
				}
			}
			if(k*(k-1)/2-tot>tot){
				S.clear();
				for(int j=1;j<=n;j++){
					if(vi[j]==0){
						S.push_back(j);
					}
				}
				inv(n,k,S);
			}
		}
		else{
			for(int j=1;j<=n;j++){
				d[j]=0;
			}
			for(int j=1;j<=n;j++){
				for(int l=j+1;l<=n;l++){
					if(vi[j]==0&&vi[l]==0&&B[j-1].ask(l-1)==0){
						d[j]++;
						d[l]++;
					}
				}
			}
			int rt=0;
			for(int j=1;j<=n;j++){
				if(rt==0&&vi[j]==0&&d[j]%2==0){
					rt=j;
				}
			}
			for(int j=1;j<=n;j++){
				if(rt==0&&vi[j]==0){
					rt=j;
				}
			}
			vi[rt]=1;
			S.clear();
			for(int j=1;j<=n;j++){
				if(vi[j]==0&&B[min(j,rt)-1].ask(max(j,rt)-1)==0){
					S.push_back(j);
				}
				if(((int)S.size())==k-1){
					S.push_back(rt);
					inv(n,k,S);
					S.clear();
				}
			}
			nS.clear();
			int sz=S.size();
			for(auto j:S){
				vi[j]=2;
				nS.push_back(j);
			}
			for(int j=1;j<=n;j++){
				if(((int)nS.size())==k){
					break;
				}
				if(vi[j]==0){
					nS.push_back(j);
				}
			}
			for(int j=1;j<=n;j++){
				if(vi[j]==2) vi[j]=0;
			}
			if(k%2==1||sz%2==0){
				int cnt=sz/2*2;
				for(int j=1;j<=cnt;j++){
					S.clear();
					for(int l=1;l<=k;l++){
						if(j==l) continue;
						S.push_back(nS[l-1]);
					}
					S.push_back(rt);
					inv(n,k,S);
				}
			}
			else{
				int cnt=sz;
				for(int j=1;j<=k-cnt;j++){
					S.clear();
					for(int l=1;l<=k;l++){
						if(j==l) continue;
						S.push_back(nS[k-l]);
					}
					S.push_back(rt);
					inv(n,k,S);
				}
			}
		}
	}
	int ans=0;
	for(int j=1;j<=n;j++){
		for(int l=j+1;l<=n;l++){
			if(B[j-1].ask(l-1)){
				ans++;
			}
		}
	}
	report(ans);
	for(auto i:fans){
		invert(i);
	}
}

#include <bits/stdc++.h>
// #define int long long
#define mid ((l+r)>>1)
#define lowbit(i) (i&(-i))
using namespace std;
bitset<3005> vis[2][205][505];
vector<int> vc[30005];
string s;
int n,k;
int acam[205][2],fail[205];
int contrj[205][2],contrl[205][2];
void buildacam(){
	queue<int> q; q.push(acam[0][s[0]-'0']);
	while(!q.empty()){
		int f=q.front(); q.pop();
		for(int i=0;i<2;i++){
			if(acam[f][i]) fail[acam[f][i]]=acam[fail[f]][i],q.push(acam[f][i]);
			else acam[f][i]=acam[fail[f]][i];
		}
	}
}
int compr(int i,int j,int l,int tp){
	return i+j*201+l*603201+tp*302203701;
}
void decompr(int &i,int &j,int &l,int &tp,int sta){
	tp=sta/302203701; sta-=tp*302203701;
	l=sta/603201; sta-=l*603201;
	j=sta/201; sta-=j*201;
	i=sta;
}
int ret[10005];
void solve(){
	cin>>n>>k>>s;
	for(int i=0;i<=n;i++) for(int j=0;j<=500;j++) vis[0][i][j].reset(),vis[1][i][j].reset();
	for(int i=0;i<=n;i++) acam[i][0]=acam[i][1]=fail[i]=0;
	for(int i=0;i<n;i++) acam[i][s[i]-'0']=i+1; buildacam();
	for(int i=0;i<=n;i++){
		for(int j=0;j<2;j++){
			vector<int> fs;
			int now=i;
			while(now!=0) fs.push_back(now),now=fail[now]; fs.push_back(now);
			contrj[i][j]=contrl[i][j]=0;
			for(auto v:fs){
				if(v==n) continue;
				if(s[v]-'0'<j) continue;
				if(s[v]-'0'>j) contrj[i][j]++,contrl[i][j]++;
				else if(v!=n-1) contrj[i][j]++;
			}
		}
	}
	int ans=0;
	int i=0,j=0,l=0,tp=0;
	int ni,nj,nl,ntp;
	vis[0][0][0][0]=1;
	vc[0].emplace_back(compr(0,0,0,0));
	while(vc[ans].size()){
		// cout<<ans<<"\n";
		for(auto v:vc[ans]){
			decompr(i,j,l,tp,v);
			// cout<<i<<" "<<j<<" "<<l<<" "<<tp<<"\n";
			if(j==k&&tp==1) break;
			for(int nxt=0;nxt<2;nxt++){
				ni=acam[i][nxt];
				nj=j+l+contrj[i][nxt];
				nl=l+contrl[i][nxt];
				ntp=tp|(ni==n);
				if(nl<=500&&nj<=k){
					if(!vis[ntp][ni][nl][nj]){
						vis[ntp][ni][nl][nj]=1;
						vc[ans+1].emplace_back(compr(ni,nj,nl,ntp));
					}
				}
			}
		}
		if(j==k&&tp==1) break;
		ans++;
	}
	if(!vc[ans].size()){
		cout<<"Impossible\n";
		for(int pos=0;pos<=ans;pos++) vc[pos].clear();
		return ;
	}
	int ai=i,aj=j,al=l,atp=tp;
	for(int pos=ans;pos>=1;pos--){
		bool fd=0;
		for(auto v:vc[pos-1]){
			decompr(i,j,l,tp,v);
			for(int nxt=0;nxt<2;nxt++){
				ni=acam[i][nxt];
				nj=j+l+contrj[i][nxt];
				nl=l+contrl[i][nxt];
				ntp=tp|(ni==n);
				if(ni==ai&&nj==aj&&nl==al&&ntp==atp){
					fd=1;
					ret[pos]=nxt; //cout<<nxt<<"\n";
					ai=i,aj=j,al=l,atp=tp;
					break;
				}
			}
			if(fd) break;
		}
		assert(fd);
	}
	for(int pos=1;pos<=ans;pos++) cout<<ret[pos]; cout<<"\n";
	for(int pos=0;pos<=ans+1;pos++) vc[pos].clear();
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int cid,t; cin>>cid>>t; while(t--) solve();
	return 0;
}
/*
1. multitest: test random order
2. multitest: endl before return
3. upper limit of binary search/long long
4. corner cases
5. non-void return value
6. fsanitize=undefined,address
7. random n in duipai
8. set.lower_bound
9. be careful with STL iterators

finally, glhf
*/
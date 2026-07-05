#include<bits/stdc++.h>
using namespace std;
int c,n,m;
long double rk[200005];
int Rk[200005];

bool ok[200005];
vector<int>p[200005];
vector<long double>S[200005];
int fa[200005],dep[200005],in[200005];
vector<int>ord;
void dfs(int now,int f){
	fa[now] = f;dep[now]=dep[f]+1;
	for(auto x:p[now]){
		if(x == f)continue;
		dfs(x,now);
		++in[now];
	}
}
void upd(int x){
	if(!in[x]){
		if(x<=n){
			for(auto e:p[x]){
				if(e==fa[x])continue;
			//	assert(in[e]);
				S[x].push_back(rk[e]);
			}
		}else{
			// all exclude x
			int xx = x-n;
			//assert(xx!=1);
			if(fa[xx]!=1){
			//	assert(in[fa[xx]+n]);
				S[x].push_back(rk[fa[xx]+n]);
			}
			for(auto e:p[fa[xx]]){
				if(e == xx or e == fa[fa[xx]])continue;
			//	assert(in[e]);
	//			cout <<" +++ " << x << " " << e << endl;
				S[x].push_back(rk[e]);
			}
		}
		in[x] = 1;
		sort(S[x].begin(),S[x].end());
		reverse(S[x].begin(),S[x].end());
	}	
}
int cmp(const vector<long double>& a,const vector<long double>& b){
	for(int i = 0;i<min(a.size(),b.size());i++){
		if(a[i]<b[i])return -1;
		if(a[i]>b[i])return 1;
	}
	if(a.size()<b.size())return -1;
	if(a.size()==b.size())return 0;
	return 1;
}
int cmp(int x,int y){
	upd(x),upd(y);
	if(rk[x]!=0 and rk[y]!=0){
		if(rk[x]<rk[y])return -1;
		if(rk[x]==rk[y])return 0;
		if(rk[x]>rk[y])return 1;
	}
	return cmp(S[x],S[y]);
}
bool ccmp(int x,int y){return (cmp(x,y) == 1);}
bool cmprk(int x,int y){return rk[x]<rk[y];}
struct node{int x;};
bool operator<(node a,node b){return ccmp(a.x,b.x);}
void topo(){
	priority_queue<node>q;
	for(int i = 1;i<=n;i++)if(!in[i])q.push((node){i});
	int lst =0 ;
	while(!q.empty()){
		int e = q.top().x;q.pop();
		//cout << " >> " << e << endl;
		if(lst){
			int s = cmp(lst,e);
		//	cout << lst << " " << e << " " << s<< endl;
		//	for(auto x:S[lst])cout << " " << x;cout << endl;
		//	for(auto x:S[e])cout << " " << x;cout << endl;
		//	assert(s!=1);
			if(cmp(lst,e) == 0)rk[e] = rk[lst];
			else rk[e] = rk[lst]+1;
		}else{
			rk[e] = 1;
		}
		lst = e;
		if(e!=1 and ((--in[fa[e]])==0))q.push((node){fa[e]});
	}
	for(int i = 1;i<=n;i++)ord.push_back(i);
	sort(ord.begin(),ord.end(),cmprk);
	
}
void calc_rk(int x){
	upd(x+n);
	int l = 0,r = ord.size()-1;
	while(l<r){
		int mid = l+r+1>>1;
		int s = cmp(ord[mid],x+n);
	//	cout <<" ?? " << ord[mid] << " " << x << " " << s << endl;
//		cout << l << " " << r << endl;
		if(s == 0){rk[x+n] = rk[ord[mid]];return;}
		if(s == -1){
			l = mid;
		}else r = mid-1;
	}
	int s = cmp(ord[l],x+n);
//	cout <<" >> " << l << " " << ord[l] << " " << s << endl;
	if(s==0){rk[x+n] = rk[ord[l]];return;}
	//assert(s == -1);
	rk[x+n] = rk[ord[l]]+1.0*dep[x]/(n+1);
	// more dep less rk

}
void dfs2(int now,int f){
	for(auto x:p[now]){
		if(x == f)continue;
		calc_rk(x);
		dfs2(x,now);
	}
}
int tot = 0;
int cnt[200005];
vector<int> find_p(int x,int y){
	vector<int>S;
	if(dep[x]<dep[y])swap(x,y);
	while(dep[x]>dep[y])S.push_back(x),x = fa[x];
	while(x!=y){
		S.push_back(x);
		S.push_back(y);
		x = fa[x],y = fa[y];
	}
	S.push_back(x);
	return S;
}
int f(int x,int y){
	if(x == y)return 1;
	int rk = Rk[y];
	int xx = x,lst = -1;
	bool ok = 0;
	while(1){
		if(xx == y){rk = Rk[lst+n];ok = 1;break;}
		if(xx == 1)break;
		lst = xx;
		xx = fa[xx];
	}
//	cout << endl <<" ?? " << x << " " << y << " " << ok << endl;
	int tt =cnt[rk-1]+1+(rk<Rk[1]);
	while(1){
		if(x == 1)break;
		if(Rk[x]<rk)--tt;
		if(Rk[x+n]<rk)++tt;
		x = fa[x];
	}
	return tt;
}
int f(int x,int y,int r){
//	cout << " ? " << x << " " << y << " " << r << " " << f(x,y) << endl;
	return f(x,y)<=r;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin >> c >> n;
	for(int i = 1;i<n;i++){
		int a,b;cin >> a >> b;
		p[a].push_back(b),p[b].push_back(a);
	}
	dfs(1,1);
	if(c == 1){
		int rt = 0;
		for(int i = 1;i<=n;i++)if(p[i].size()==n-1)rt = i;
		cin >> m;
		for(int i = 1;i<=m;i++){
			int s,t,ox,oy,r;cin >> s >> t >> ox >> oy >> r;
		//	if(i!=18)continue;
			vector<int>Sx,Sy;
			if(ox == 1)Sx = find_p(s,t);
			else Sx.push_back(s);
			if(oy == 1)Sy = find_p(s,t);
			else Sy.push_back(t);
			int tot = 0;
			for(auto x:Sx){
				for(auto y:Sy){
					int rr = 0;
					if(x == rt){
						if(y == rt)rr = 1;
						else rr = 2;
					}else{
						if(x == y)rr = 1;
						else if(y == rt)rr = 2;
						else rr = 3;
					}
					tot += (rr<=r);
				}
			}
		//	if(i == 18)cout << " >> " << rt << " " << s << " " << t << " " << ox << " " << oy << " "<< r << " " << tot << endl;
			cout << tot << '\n';
		}
		return 0;
	}
	
	topo();
//	for(int i = 1;i<=n;i++)cout << rk[i] << " ";
//	cout << endl;
//	return 0;
	dfs2(1,1);
	//for(int i = 1;i<=n;i++)cout << rk[i] << " ";cout << endl;
//	cout <<" ??? " << S[5].size() << " " << S[2].size() << endl;
//	for(int i = n+2;i<=2*n;i++){
//		for(int j = 1;j<=n;j++){
//			cout << " >> " << i << " " << j << " " << cmp(i,j) << endl;
//		}
//	}
//	for(int i = n+1;i<=2*n;i++)cout << " " << rk[i];cout << endl;
	//lisanhua
	vector<long double>qwq;
	for(int i = 1;i<=2*n;i++)if(i!=n+1)qwq.push_back(rk[i]);
	sort(qwq.begin(),qwq.end());qwq.erase(unique(qwq.begin(),qwq.end()),qwq.end());
	for(int i = 1;i<=2*n;i++)if(i!=n+1)Rk[i] = lower_bound(qwq.begin(),qwq.end(),rk[i])-qwq.begin()+1;
//	for(int i = 1;i<=2*n;i++)cout << Rk[i] << " ";cout << endl;
	tot = qwq.size();
	for(int i = 1;i<=2*n;i++)Rk[i] = tot-Rk[i]+1;
	for(int i = 1;i<=n;i++)cnt[Rk[i]]++;
	for(int i = 1;i<=tot;i++)cnt[i]+=cnt[i-1];
//	for(int i = 1;i<=n;i++){
//		for(int j = 1;j<=n;j++){
//			cout << f(i,j) << " ";
//	}	
//		cout << endl;
//	}
//	return 0;
	cin >> m;
	for(int i = 1;i<=m;i++){
		int s,t,ox,oy,r;
		cin >> s >> t >> ox >> oy >> r;
		if(r == 1 and (ox or oy)){
			int len = find_p(s,t).size();
			if(ox == 1 and oy == 1)cout << len << '\n';
			else cout << 1 << '\n';
			continue;
		}
	//	if(i!=170)continue;
		vector<int>Sx,Sy;
		if(ox == 1)Sx = find_p(s,t);
		else Sx.push_back(s);
		if(oy == 1)Sy = find_p(s,t);
		else Sy.push_back(t);
		int tot =0;
		for(auto x:Sx){
			for(auto y:Sy){
				tot += f(x,y,r);
			}
		}
		//if(i == 170)cout << " !!! " << s << " " << t << " " << ox << " " << oy << " " << r << " " << tot << endl;
		cout << tot << '\n';
	}

	return 0;
}/*

g++ industry.cpp -o industry -std=gnu++14 -static -O2

*/
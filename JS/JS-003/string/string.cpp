#include<bits/stdc++.h>
using namespace std;
const int inf = 1000000;
bool st;
struct node{short k,j,l;};
int n,K,cid;
char s[205];
int pi[205],dep[205];
int dis[3005][83][405];
short lst[3005][83][405];
bool v[3005][83][405];
pair<int,int> nxt[205][2];
/*
cnt pos
*/

queue<node>q;
node e;
void upd(int k,int j,int l,int d,bool c){
	if(k>K)return;
	if(dis[k][j][l]>d){
		dis[k][j][l] = d;
		q.push((node){(short)k,(short)j,(short)l});
		lst[k][j][l] = e.l;
		v[k][j][l] = c;
	}
}
bool ed;
void check(string t){
	int tot = 0;
	bool ok = 0;
	for(int i = 0;i<t.size();i++){
		for(int j = i;j<t.size();j++){
			if(j-i+1>n)break;
			if(s[j-i+1]>t[j]){
				tot+=(t.size()-j);
				break;
			}	
			if(s[j-i+1]<t[j])break;
			tot+=(j-i+1!=n);
			if(j-i+1==n)ok = 1;
		}
	}
	assert(ok);
	assert(tot == K);
}
void solve(){
	cin >> n >> K;for(int i = 1;i<=n;i++)cin >> s[i];
	//n = rand()%50+1;K = 1000+rand()%2000+1;for(int i = 1;i<=n;i++)s[i] = rand()%2+'0';
	int j = 0;
	for(int i = 2;i<=n;i++){
		while(j and s[j+1]!=s[i])j = pi[j];
		if(s[j+1]==s[i])++j;
		pi[i] = j;
	}
//	cout << " !!! " << endl;
//	for(int i = 1;i<=n;i++)cout << " " << pi[i];cout << endl;
	dep[0] = 0;
	for(int i = 1;i<=n;i++)dep[i] = dep[pi[i]]+1;dep[n]-=1;
	for(int i = 0;i<=n;i++){
		vector<int>S;
		int now = i;
		while(now)S.push_back(now),now = pi[now];
		S.push_back(0);
		reverse(S.begin(),S.end());
		for(int j = 0;j<2;j++){
			int cc = 0,pp = 0;
			for(auto x:S)if(x!=n and s[x+1]>'0'+j)++cc;
			for(auto x:S)if(x!=n and s[x+1]=='0'+j)pp = x+1;
			nxt[i][j] = {cc,pp};
		}
	}
//	for(int i = 0;i<=n;i++){
///		for(int j = 0;j<2;j++){
	//		cout << nxt[i][j].first << " " << nxt[i][j].second << endl;
	//	}
	//	cout <<" ---- " << endl;
	//}
	//return;
	int lim = 3;
	while((lim)*(lim-1)/2<=K)++lim;
	for(int i = 0;i<=K;i++)for(int j = 0;j<=lim;j++)for(int k = 0;k<=2*n+1;k++)dis[i][j][k] = inf;
	dis[0][0][0] = 0;
	q.push((node){0,0,0});
	//cout <<" ??? " << q.size() << endl;
	while(!q.empty()){
		e = q.front();q.pop();
		int k = e.k,j = e.j,l = e.l/2,s = e.l&1;
	//	cout << " ?? " << k << " " << j << " " << l << " " << s << endl;
		int d = dis[k][j][e.l];
		if(k == K and s ==1)break;
		for(int i = 0;i<2;i++){
			int to = nxt[l][i].second,cc = nxt[l][i].first;
			upd(k+dep[to]+j+cc,j+cc,(to<<1)|(s|(to==n)),d+1,i);
		}
	}
	while(!q.empty())q.pop();
	int res = inf;
	node cur;
	for(int i = 0;i<=lim;i++)for(int j = 0;j<=n;j++){
		if(dis[K][i][2*j+1]>=inf)continue;
		if(dis[K][i][2*j+1]<res){
			res = dis[K][i][2*j+1];
			cur = (node){(short)K,(short)i,(short)(2*j+1)};
		}
	}
	if(res == inf){cout << "Impossible" << endl;return;}
	string ans;
	while(cur.k!=0 or cur.j!=0 or cur.l!=0){
		//cout <<" ?? " << cur.k << " " << cur.j << " " << cur.l << endl;
		int cc = v[cur.k][cur.j][cur.l];
		ans+=(char)(cc+'0');
		auto e = lst[cur.k][cur.j][cur.l];
		cur.l = e;
		int ll = cur.l/2;
		int cnt = nxt[ll][cc].first,to = nxt[ll][cc].second;
		int d = cur.j-nxt[ll][cc].first;
		cur.k = cur.k-dep[to]-cur.j;
		cur.j = d;

	}
	//assert(ans.size() == res);
	reverse(ans.begin(),ans.end());
	//cout << ans.size() << endl;
	cout << ans << endl;
	//check(ans);
	for(int i = 1;i<=n;i++)s[i] = 0;
}
signed main(){
	srand(time(0));
	//cout << (&st-&ed)/1024/1024 << endl;
//	freopen("in.in","r",stdin);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int t;
	cin >> cid >> t;
	//t = 1000;
	while(t--)solve();
}/*

g++ string.cpp -o qwq -std=gnuc++14 -fsanitize=address,undefined

*/
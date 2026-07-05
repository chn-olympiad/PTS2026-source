//GZ-038 张景奕 北京师范大学贵阳附属中学
#include <bits/stdc++.h>

using namespace std;
const int N=4006;
//const int N=1e5+6;
int c,n;
vector <int> t[N];
int m;
int S[N],T[N],o[N][2],r[N];
vector <int> a[N];
typedef string bit;
bit b[N];
bitset <N> ans;

void dfs(int u,int fa=0) {
	vector <bit > arr;
	for(auto v:t[u]) {
		if(v==fa) continue;
		dfs(v,u);
		arr.push_back(b[v]);
	}
	sort(arr.begin(),arr.end());
//	for(int i=0,j=arr.size()-1;i<j;i++,j--) swap(arr[i],arr[j]);
	b[u]="{";
	for(int i=0;i<arr.size();i++) {
		b[u]+=arr[i];
	}
	b[u]+="}";
}

int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin>>c>>n;
	int p,q;
	for(int i=1;i<n;i++) {
		cin>>p>>q;
		t[p].push_back(q);
		t[q].push_back(p);
	}
	if(true) {
		cin>>m;
		for(int i=1;i<=m;i++) {
			cin>>S[i]>>T[i]>>o[i][0]>>o[i][1]>>r[i];
			a[S[i]].push_back(i);
		}
		for(int i=1;i<=n;i++) {
			if(a[i].size()) {
				for(int j=1;j<=n;j++) b[j]="";
				dfs(i); 
				priority_queue <bit> pq;
				map <bit,int> ind;
				for(int j=1;j<=n;j++)
					pq.push(b[j]);
				int tot=n;
				for(;pq.size();pq.pop())
					ind[pq.top()]=tot--;
				for(int j=0;j<a[i].size();j++) {
//					cerr<<a[i][j]<<" "<<ind[b[T[a[i][j]]]]<<" "<<b[T[a[i][j]]]<<endl;
					if(ind[b[T[a[i][j]]]]<=r[a[i][j]]) {
						ans[a[i][j]]=1;
					}
				}
			}
		}
		for(int i=1;i<=m;i++) {
			if(ans[i]) cout<<"1\n";
			else cout<<"0\n";
		}
		return 0;
	}
	
	return 0;
}

//{{}{}{}{{}}{{}{}{{}}}}

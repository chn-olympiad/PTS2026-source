#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t) {return;}
const int N=505;
set<int> G[N];
int ok[N][N];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    for(int i=1; i<=n; i++) for(int j=1; j<=n; j++) ok[i][j]=false;
    for(int i=1; i<=n; i++) G[i].clear();
    for(int i=1; i<=m; i++) {
        int uu=u[i-1],vv=v[i-1];
        ok[uu][vv]=ok[vv][uu]=true;
    }
    if(k==2) {
    	report(n*(n-1)/2);
    	for(int i=1; i<=n; i++) for(int j=i+1; j<=n; j++) {
    		if(!ok[i][j]) {
    			vector<int> tmp;
    			tmp.push_back(i),tmp.push_back(j);
    			invert(tmp);
			}
		}
		return;
	}
    set<int> s;
    for(int i=1; i<=n; i++) for(int j=1; j<=n; j++) if(i!=j&&!ok[i][j]) {
        G[i].insert(j);
        if(G[i].size()==2) s.insert(i);
    }
    int sum=n*(n-1);
    for(int i=1; i<=n; i++) sum-=G[i].size()%2;
    report(sum/2);
    while(!s.empty()) {
        int u=*s.begin();
        s.erase(s.begin());
        int a=*G[u].begin();G[u].erase(G[u].begin());
        int b=*G[u].begin();G[u].erase(G[u].begin());
        vector<int> tmp;
        tmp.push_back(u),tmp.push_back(a),tmp.push_back(b);
        invert(tmp);
        G[a].erase(u),G[b].erase(u);
        if(G[a].find(b)!=G[a].end()) {
            G[a].erase(b),G[b].erase(a);
            if(G[a].size()<2) s.erase(a);
            if(G[b].size()<2) s.erase(b);
        } else {
            G[a].insert(b),G[b].insert(a);
        }
        if(G[u].size()>=2) s.insert(u);
    }
}

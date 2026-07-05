#include "starmap.h"
#include<bits/stdc++.h>
#define look_time cerr<<(clock()-Time)*1.0/CLOCKS_PER_SEC<<"\n"
#define look_memory cerr<<abs(&M2-&M1)/1024.0/1024.0<<"\n"
using namespace std;

const int MAXN=1003;
int du[MAXN];
priority_queue<int> q;
set<int> s[MAXN];
struct node{
	int x,y,z;
};
vector<node> vec;

void init(int c, int t) {
    return;
}

void solve1(int n,int m,int k,int p){
	int mx=0;
	for(int i=1;i<=n;i++){
		int sz=s[i].size();
		mx=std::max(mx,sz);
	}
	int ans=m;
	vec.clear();
	std::vector<int> t;
	while(mx>1){
		for(int i=1;i<=n;i++){
			if(s[i].size()>1){
				t.clear();
				for(auto x:s[i]) t.push_back(x);
				for(int j=0;j<t.size()-1;j+=2){
					int x=t[j],y=t[j+1];
					ans+=2;
					s[i].erase(x);
					s[i].erase(y);
					s[x].erase(i);
					s[y].erase(i);
					if(s[x].find(y)!=s[x].end()){
						ans++;
						s[x].erase(y);
						s[y].erase(x);
					}else{
						ans--;
						s[x].insert(y);
						s[y].insert(x);
					}
					vec.push_back((node){i,x,y});
				}
			}
		}
		mx=0;
		for(int i=1;i<=n;i++){
			int sz=s[i].size();
			mx=std::max(mx,sz);
		}
	}
//	printf("ans=%d\n",ans);
	report(ans);
	for(auto tmp:vec){
//		printf("%d %d %d\n",tmp.x,tmp.y,tmp.z);
		invert(std::vector<int>{tmp.x,tmp.y,tmp.z});
	}
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if(k==3){
    	for(int i=1;i<=n;i++){
    		s[i].clear();
    		for(int j=1;j<=n;j++){
    			if(i!=j) s[i].insert(j);
			}
		}
		for(int i=0;i<m;i++){
			s[u[i]].erase(v[i]);
			s[v[i]].erase(u[i]);
		}
    	solve1(n,m,k,p);
    	return;
	}
    for(int i=1;i<=n;i++) du[i]=n-1;
    for(int i=0;i<m;i++){
    	du[u[i]]--;
    	du[v[i]]--;
	}
	while(!q.empty()) q.pop();
	for(int i=1;i<=n;i++) q.push(du[i]);
	std::vector<int> t;
	while(1){
		int sum1=0,sum2=0;
		t.clear();
		for(int i=1;i<=k;i++){
			int x=q.top();
			q.pop();
			t.push_back(x);
			sum1+=x;
			sum2+=abs(x-(k-1));
		}
		if(sum1>sum2){
			for(auto x:t) q.push(abs(x-(k-1)));
		}else{
			for(auto x:t) q.push(x);
			break;
		}
	}
	int tot=0;
	while(!q.empty()){
		tot+=q.top();
		q.pop();
	}
	int ans=n*(n-1)/2-(tot/2);
    report(ans);
}

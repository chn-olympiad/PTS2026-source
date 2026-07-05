#include<bits/stdc++.h>
#include "starmap.h"
#define fir first
#define se second
using namespace std;
typedef long long ll;
typedef pair<int,int> PII;
namespace LLDXJW{
const int N=505;
void init(int c,int t) {
	
}
int d[N];
int ed[N][N];
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
	memset(d,0,sizeof(d));
	memset(ed,0,sizeof(ed));
	for(int i=0;i<m;i++) 
		ed[u[i]][v[i]]=ed[v[i]][u[i]]=1;
	for(int i=1;i<=n;i++) d[i]=n-1;
	for(int i=0;i<m;i++) 
		d[u[i]]--,d[v[i]]--;
	int ans=n*(n-1)/2;
	int cnt=0;
	for(int i=1;i<=n;i++) if(d[i]&1) cnt++;
	ans-=cnt/2;
	if(k&1) report(ans);
	else report(n*(n-1)/2);
	if(k==3) {
		for(int x=1;x<=n;x++) {
			vector<int>vec;
			if(d[x]&1^1) {
				for(int y=x+1;y<=n;y++) 
					if(!ed[x][y]) vec.push_back(y);
			}else {
				int t=-1;
				for(int y=x+1;y<=n;y++) 
					if(d[y]&1) {
						t=y; d[y]^=1; 
						if(ed[x][y]) vec.push_back(y);
						break;
					}
				for(int y=x+1;y<=n;y++) 
					if(y!=t&&!ed[x][y]) vec.push_back(y);
			}
			for(int i=0;i<vec.size();i+=2) {
				vector<int>inp;
				inp.push_back(x);
				inp.push_back(vec[i]);
				inp.push_back(vec[i+1]);
				ed[vec[i]][vec[i+1]]^=1;
				ed[vec[i+1]][vec[i]]^=1;
				invert(inp);
			}
		}
		return ;
	}
}
}

void init(int c, int t) {
    LLDXJW::init(c,t);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    LLDXJW::starmap(n,m,k,p,u,v);
}

/*
report(6);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});
*/

/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/

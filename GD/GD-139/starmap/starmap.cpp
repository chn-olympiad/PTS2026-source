#include "starmap.h"
using namespace std;
bool MB1;
const int N=1e5+10;
int in[N];
void report(int c);
void invert(std::vector<int> s);
void init(int c, int t){
	
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(int i=0;i<m;i++){
		int x=u[i],y=v[i];
		in[x]++,in[y]++;
	}
	int cnt=0;
	for(int i=1;i<=n;i++) if(in[i]%2==1) cnt++;
	if(n%2==1){
		report((n-1)*(n)/2-cnt);
		vector<int> s;
		s.clear();
		invert(s);
	}
	else{
		int hav=n*(n-1)/2-(n/2);
		report(hav+cnt); 
		vector<int> s;
		s.clear();
		invert(s);		
	}
}



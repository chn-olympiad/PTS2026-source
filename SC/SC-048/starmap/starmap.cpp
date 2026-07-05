#include "starmap.h"
#include <bits/stdc++.h>
void init(int c, int t);
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v);
void report(int c);
void invert(std::vector<int> s);

using namespace std;
const int N=505,INF=0x3f3f3f3f;
bool bjt[N][N];
int _n,_k;
void init(int c, int t){
	
}
int sta[N];
int ss(int x,int now,int rest_cnt){
	if(rest_cnt>_n-x+1) return -INF;
	if(now+(rest_cnt)*(_k-rest_cnt)+(rest_cnt)*(rest_cnt-1)/2<=0) return -INF;
	if(rest_cnt==0) return now;
	for(int i=x;i<=_n;i++){
		int tmp=now;
		for(int j=1;j<=sta[0];j++){
			int val1=bjt[i][sta[j]],val2=val1^1;
			tmp+=val2-val1;
			bjt[i][sta[j]]=bjt[sta[j]][i]=val2;
		}
		
		sta[++sta[0]]=i;
		int val=ss(i+1,tmp,rest_cnt-1);
		if(val>0) return val;
		sta[0]--;
		
		for(int j=1;j<=sta[0];j++){
			int val2=bjt[i][sta[j]]^1;
			bjt[i][sta[j]]=bjt[sta[j]][i]=val2;
		}
	}
	return -INF;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v){
	_n=n,_k=k;
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) bjt[i][j]=0;
	for(int i=0;i<m;i++) bjt[u[i]][v[i]]=bjt[v[i]][u[i]]=1;
	memset(sta,0,sizeof(sta));
	
	int tmp_calc,ans=m;
	vector<vector<int>> rrr;
	int cnt=0;
	do{
		if(++cnt>p) break;
		tmp_calc=ss(1,0,k);
		if(tmp_calc>0){
			ans+=tmp_calc;
			vector<int> s;
			assert(sta[0]==k);
			for(int i=1;i<=k;i++) if(sta[i]<1||sta[i]>n) exit(0);
			for(int i=1;i<=k;i++) s.push_back(sta[i]);
			rrr.push_back(s);
//			printf("+++");
			sta[0]=0;
		}
	}while(tmp_calc>0);
	
//	printf("#%d\n",ans);
	report(ans);
	for(auto &s:rrr) invert(s);
}
/*
k=3s
易知顺序不重要，那么没有必要主动做减少数量的操作，

那么照这个思路可以写出一个贪心
 
*/
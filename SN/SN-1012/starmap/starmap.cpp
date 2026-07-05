//SN-1012 刘昱辰 西安市铁一中学
#include "starmap.h"
//#include "grader.cpp"
#include<bits/stdc++.h>
using namespace std;
const int MAXN=500;
int mp[MAXN+5][MAXN+5];
int gn,gm,gk,gp,ans;
void init(int c, int t){
	return;
}
vector<vector<int>>st;
void dfs(int step,int num,vector<int> tmp,vector<vector<int>> nowf);
void choose(int flag,int ls,int now,int step,int num,vector<int> ltmp,vector<int> tmp,vector<vector<int>> nowf){
//	cout<<"ch("<<flag<<' '<<ls<<' '<<now<<' '<<step<<' '<<num<<'-';
//	for(int i=0;i<ltmp.size();i++) cout<<ltmp[i]<<' ';cout<<endl;
	if(now>=gk){
		if(!flag) return;
//		cout<<"choose:";
		int cnt=0;
		for(int i:tmp){
			for(int j:tmp){
				if(j>=i) break;
				if(mp[j][i]==1){
					mp[j][i]=0;
					cnt--;
				}else{
					mp[j][i]=1;
					cnt++;
				}
			}
//			cout<<i<<' ';
		}
//		cout<<endl;
		nowf.push_back(tmp);
		dfs(step+1,num+cnt,tmp,nowf);
		nowf.pop_back();
		for(int i:tmp){
			for(int j:tmp){
				if(j>=i) break;
				if(mp[j][i]==1){
					mp[j][i]=0;
				}else{
					mp[j][i]=1;
				}
			}
		}
		return;
	}
	for(int i=ls+1;i+gk-now-1<=gn;i++){
		if(!flag && i<ltmp[now]) continue;
		if(i>ltmp[now]) flag++;
		tmp.push_back(i);
		choose(flag,i,now+1,step,num,ltmp,tmp,nowf);
		tmp.pop_back();
		if(i>ltmp[now]) flag--;
	}
}
void dfs(int step,int num,vector<int> tmp,vector<vector<int>> nowf){
//	cout<<"dfs:"<<step<<' '<<num<<endl;
	vector<int>ltmp(tmp);
	if(tmp.empty()) ltmp.resize(gk);
	if(num>ans){
		ans=num;
		st=nowf;
	}
//	cout<<1<<endl;
	if(step>=gp) return;
//	cout<<2<<endl;
	tmp.clear();
//	cout<<3<<endl;
	choose(0,0,0,step,num,ltmp,tmp,nowf);
//	cout<<4<<endl;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	st.clear(),gn=n,gm=m,gk=k,gp=p,ans=0;
	memset(mp,0,sizeof(mp));
	for(int i=0;i<m;i++){
		mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
	}
	vector<int>emptmp1;
	vector<vector<int>>emptmp2;
	emptmp1.clear(),emptmp2.clear();
	dfs(0,m,emptmp1,emptmp2);
	report(ans);
	for(int i=0;i<st.size();i++) invert(st[i]);
	return;
}


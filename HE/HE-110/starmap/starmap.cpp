//#include"grader.cpp"
#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
constexpr int N=501,B=20;
int Id,T;
vector<int>pl;
vector<vector<int> >magic;
void init(int c,int t){
	Id=c,T=t;
    return;
}
void dfs(int stp,int n,int k){
	if(stp>k){
		magic.push_back(pl);
		return;
	}
	for(int i=pl.empty()?1:pl.back()+1;i+(k-stp)<=n;i++){
		pl.push_back(i);
		dfs(stp+1,n,k);
		pl.pop_back();
	}
	return;
}
struct graph{
	bitset<B>to[B];
	graph(){}
	graph(vector<int>u,vector<int>v){
		for(int i=0;i<u.size();i++)
			to[u[i]][v[i]]=to[v[i]][u[i]]=1;
	}
	int qans(){
		int cnt=0;
		for(int i=1;i<B;i++)
			cnt+=to[i].count();
		cnt/=2;
		return cnt;
	}
};
struct G{
	bitset<N>to[N];
	G(){}
	G(vector<int>u,vector<int>v){
		for(int i=0;i<u.size();i++)
			to[u[i]][v[i]]=to[v[i]][u[i]]=1;
	}
	int qans(){
		int cnt=0;
		for(int i=1;i<N;i++)
			cnt+=to[i].count();
		cnt/=2;
		return cnt;
	}
};
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	if(5<=Id&&Id<=7){
		G cur(u,v);
		auto flp=[&](int x,int y)->void{
			cur.to[x].flip(y),cur.to[y].flip(x);
		};
		vector<tuple<int,int,int> >ans;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<n;j++){
				if(!cur.to[i][j]){
					flp(i,j),flp(i,n),flp(j,n);
					ans.push_back(make_tuple(i,j,n));
				}
			}
		}
		for(int fl=0,lst,i=1;i<n;i++){
			if(!cur.to[i][n]){
				if(!fl)
					lst=i;
				else{
					ans.push_back(make_tuple(lst,i,n));
					lst=fl=0;
				}
			}
		}
		report(cur.qans());
		for(auto t:ans)
			invert(vector<int>({(get<0>(t)),(get<1>(t)),(get<2>(t))}));
		return;
	} 
	int tmp=100000;
	magic.clear();
	dfs(1,n,k);
	graph start(u,v);
	pair<graph,vector<int> >ans={start,vector<int>()};
	queue<pair<graph,vector<int> > >q;
	q.push(ans);
	while(!q.empty()&&tmp--){
		graph cur=q.front().first;
		vector<int>a=q.front().second;
		q.pop();/*
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				cerr<<cur.to[i][j]<<" \n"[j==n];*/
		if(cur.qans()>ans.first.qans())
			ans={cur,a};
		for(int i=a.empty()?0:a.back()+1;i<magic.size();i++){
			a.push_back(i);
			for(int j=0;j<magic[i].size();j++)
				for(int k=0;k<magic[i].size();k++){
					if(j==k)
						continue;
					int a=magic[i][j],b=magic[i][k];
					int v=cur.to[a][b];
					cur.to[a][b]=v^1;
				}
			q.push({cur,a});
			a.pop_back();
			for(int j=0;j<magic[i].size();j++)
				for(int k=0;k<magic[i].size();k++){
					if(j==k)
						continue;
					int a=magic[i][j],b=magic[i][k];
					int v=cur.to[a][b];
					cur.to[a][b]=v^1;
				}
		}
	}
//	cerr<<tmp<<'\n';
	report(ans.first.qans());
	if(ans.second.size()>p)
		return;
	for(auto pp:ans.second)
		invert(magic[pp]);
	return;
}//这个题不会，就在这写游记吧\
根据计划不从 T1 开题\
由于前两个是交互，果断开 T3，这把暗自给自己加油有交互翻盘轻轻松松，当然显然我说的翻盘不是进队只是让我的成绩强一点\
9:47 写好 T3 8pts，太困难了，全是空集符号的我还不知道怎么比大小，差评（12:56 upd 会比大小了，但是还是不会题目的任何超过 8pts）\
经过尝试，发现不会 T2 任何分暂时，于是开 T1\
遇到交互优势在我，我可是只能切黄题的时候就把百万富翁切了的\
11:33 拿下 T1\
11:55 游记写到了这句话\
12:00 我就要继续思考了，先吃点东西嘿嘿\
太难了，准备骗分！\
12:45 写了个暴力，但是感觉过不去前两个点，太难了啊\
我不会又沦落到和去年一样 D2T2 分都没有吧\
不过这次至少比 NOIP 分高的同时应该超过 100pts了\
昨天的 T1 不会期望导致我确实到不了 200pts\
最终得分疑似 8+30+12+100+0+8=158 

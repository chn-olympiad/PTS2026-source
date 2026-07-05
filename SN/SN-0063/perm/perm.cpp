//蔡青辰 SN-0063 西安高新区第三初级中学 
//大家好我叫FFT，我又回来了。
//昨天T1由于没有预处理逆元没有跑到O(n^3)。
//由于FFT太蒻了不会NTT所以没有跑到O(n^2logn)。 
//今天继续加油。
//那个搞笑的帖子是什么我想起来了。
//好像叫行为大赏喽。 
//神奇的交互题，一个半小时看懂题面。
//看没看懂还不知道，预计0分CE，最好情况40分。
//话说要这种“新编程理念 ”有什么用。
//希望CCF回头是岸。 
#include"perm.h"
#include<iostream>
#include<bitset>
#include<vector>
using namespace std;
int C,T,mex[100][100],N,mx,a[100];
bool cor,rc;
bitset<100> usd;
bitset<101> vis;
vector<int> ans;
void init(int c, int t){
	C=c,T=t;
    return;
}void dfs(int x){
	if(x!=N){
		for(int i=0;i<N;i++){
			if(!usd[i]){
				a[x]=i,mx=0,cor=1,vis.reset();
				for(int j=x;j>=0;j--){
					vis[a[j]]=1;
					while(vis[mx])mx++;
					cor&=(mex[j][x]==mx);
				}if(cor){
					usd[i]=1,dfs(x+1),usd[i]=0;
					if(rc)return;
				}a[x]=0; 
			}
		}
	}else{
		for(int i=0;i<N;i++)ans.push_back(a[i]);
		rc=1;
	}return;
}vector<int> perm(int n){
    for(int i=0;i<n;i++){
    	for(int j=i;j<n;j++)mex[i][j]=query(i,j);
	}ans.clear(),usd.reset(),rc=0,N=n,dfs(0);
	return ans;
}//FFT_NTT_Cthtolly_ODT_CSP_J_S_NOIP_SNOI_++RP 

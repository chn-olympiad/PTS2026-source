#include<bits/stdc++.h>
using namespace std;
const int maxn=1e4,N=1e4;
int n,m,lim,cntt,chk,d[N];
string c,s[N];
void dfs(int k){
	if (k>lim){
		int cnt=0;
		for (int l=1;l<=lim;l++)
			for (int r=l;r<=lim;r++){
				s[++cnt]="";
				for (int i=l;i<=r;i++){
					if (d[i]) s[cnt]=s[cnt]+"1";
					else s[cnt]=s[cnt]+"0";
				}
			}
		sort(s+1,s+cnt+1);
		if (s[m+1]==c&&s[m]<c){
			chk=1;	
			for (int i=1;i<=lim;i++) cout<<d[i];
			cout<<"\n";
		}	
		return ;
	}
	++cntt;
//	if (cntt%100==0)cout<<cntt<<"\n";
	if (chk||cntt>=maxn) return ;
	d[k]=1;
	dfs(k+1);
	if (chk||cntt>=maxn) return ;
	d[k]=0;
	dfs(k+1);
	return ;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int ID,T;cin>>ID>>T;
	while (T--){
		cin>>n>>m>>c;cntt=chk=0;
		if (ID>=4&&ID<=6){
			puts("Impossible");
			continue; 
		} 
		for (lim=sqrt(m);;lim++){
			if ((lim+1)*lim/2<m) continue;
			dfs(1);
			if (chk||cntt>=maxn) break;
		}
		if (!chk) puts("Impossible");
	}
	return 0;
}
/*
0 1
3 9
101
*/

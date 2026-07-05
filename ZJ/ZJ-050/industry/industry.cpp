#include<bits/stdc++.h>
using namespace std;
vector<int> a[100044];
int c,n,m,z,x,s,t,y,r;
int ss[2044][2044],s1[2044];
void dfs(int q,int w){
	int len=a[q].size();
	for(int i=0;i<len;i++){
		int e=a[q][i];
		if(e!=w){
			dfs(e,q);
			for(int j=1;j<s1[e];j++){
				ss[q][j]+=ss[e][j];
			}
			ss[q][s1[e]]++;
			s1[q]=max(s1[q],s1[e]+1);
		}
	}
	if(len==1&&w!=0){
		s1[q]=1;
	}
	return;
}
bool check(int q,int w){
	for(int i=n;i>=1;i--){
		if(ss[q][i]<ss[w][i]){
			return 1;
		}
	}
	return 0;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=2;i<=n;i++){
		cin>>z>>x;
		a[z].push_back(x);
		a[x].push_back(z);
	}
	int wz;
	if(c==1){
		for(int i=1;i<=n;i++){
			if(a[i].size()>1){
				wz=i;
				break;
			}
		}
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		int ans=0;
		cin>>s>>t>>x>>y>>r;
		if(s==t){
			ans=1;
		}
		else if(c==1){
			if(s!=wz&&t!=wz){
				if(x==0&&y==0){
					if(r>=3)ans=1;
				}
				else if((x==1&&y==0)||(x==0&&y==1)){
					if(r>=3)ans++;
					if(r>=2)ans++;
					if(r>=1)ans++;
				}
				else{
					if(r>=3)ans+=2;
					if(r>=2)ans+=4;
					if(r>=1)ans+=3;
				}
			}
			else{
				if(x==0&&y==0){
					if(r>=2)ans=1;
				}
				else if((x==1&&y==0)||(x==0&&y==1)){
					if(r>=2)ans++;
					if(r>=1)ans++;
				}
				else{
					if(r>=2)ans+=2;
					if(r>=1)ans+=2;
				}
			}
		}
		else if(c>=3&&c<=11){
			memset(ss,0,sizeof ss);
			memset(s1,0,sizeof s1);
			dfs(s,0);
			int sl=1;
			for(int j=1;j<=n;j++){
				if(check(t,j))sl++;
			}
			if(sl<=r)ans=1;
		}
		cout<<ans<<"\n";
	}
	return 0;
}

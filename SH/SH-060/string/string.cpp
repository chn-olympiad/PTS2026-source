#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
char s[205];
namespace Sol1{
	bool vis;
	string st1,st2;
	void check(int len,int st){
		bool v1=0;int sum=0;
		st2="";
		for(int i=1;i<=n;i++)st2=st2+s[i];
		for(int i=1;i<=len;i++)
			for(int j=i;j<=len;j++){
				st1="";
				for(int k=i;k<=j;k++)
					st1=st1+char('0'+((st>>k-1)&1));
				// if(len==2 && st==1){
				// 	cout<<"***"<<st1<<'\n';
				// }
				if(st1==st2)v1=1;
				else if(st1<st2)sum++;
			}
		if(v1 && sum==k)vis=1;
	}
	void work(){
		while(t--){
			scanf("%d%d%s",&n,&k,s+1);
			for(int i=n;i<=15 && !vis;i++)
				for(int j=0;j<(1<<i) && !vis;j++){
					check(i,j);
					if(vis){
						for(int k=1;k<=i;k++)printf("%d",(j>>k-1)&1);
						puts("");
					}
				}
			if(!vis)puts("Impossible");
			vis=0;
		}
	}
}
namespace Sol2{
	int f[2005];
	int g[2005],fr[2005];
	vector<int> res;
	void work(){
		while(t--){
			scanf("%d%d%s",&n,&k,s+1);
			for(int i=1;i<n;i++)f[i]=f[i-1]+i;
			for(int i=n;i<=2000;i++)f[i]=f[i-1]+n-1;
			if(k<f[n]){
				puts("Impossible");
				continue;
			}
			memset(g,0x3f,sizeof(g));
			memset(fr,0,sizeof(fr));
			for(int i=n;i<=2000;i++)
				if(f[i]<=k)
					g[f[i]]=i,fr[f[i]]=0;
			for(int i=2000;i>=1;i--)
				for(int j=k;j>=f[i];j--){
					if(g[j]>g[j-f[i]]+1+i){
						g[j]=g[j-f[i]]+i+1;
						fr[j]=j-f[i];
					}
				}
			int u=k;res.clear();
			// for(int i=1;i<=k;i++)printf("%d ",fr[i]);puts("");
			while(1){
				// printf("%d \n",u);
				int la=fr[u];
				if(la!=0)res.push_back(g[u]-g[la]-1);
				else{
					res.push_back(g[u]);
					break;
				}
				u=la;
			}
			for(int i=0;i<res.size();i++){
				for(int j=1;j<=res[i];j++)putchar('0');
				if(i!=res.size()-1)putchar('1');
			}
			puts("");
		}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d\n",&c,&t);
	if(c<=3)Sol1::work();
	else if(c<=6)Sol2::work();
	return 0;
}
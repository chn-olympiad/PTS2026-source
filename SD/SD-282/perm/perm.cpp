#include<bits/stdc++.h>
#include "perm.h" 
#define N 30100

using namespace std;
int read(){
	int x=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*f;
}		
int d[N],ans[N];
bool bj[N];		
int query(int l,int r){return read();}
void init(int c,int t){
	while(t--){
		int n=read(),res=0;		
		for(int i=0;i<=n-1;i++)d[i]=ans[i]=bj[i]=0;
		vector<int>perm(n,0);
		perm.clear();
		for(int i=0;i<=n-1;i++)perm.push_back(read());
		if(perm[0]==0){
			for(int i=0;i<=n-1;i++)d[i]=query(0,i-1);
			for(int i=1;i<=n-1;i++){
				if(d[i]!=d[i-1])ans[i]=d[i-1];					
				bj[d[i-1]]=1;			
			}
			int cnt=0;
			for(int i=1;i<=n-1;i++){
				if(ans[i]==0){
					while(bj[++cnt]);
					ans[i]=cnt;
				}
			}
			for(int i=0;i<=n-1;i++)cout<<ans[i]<<" ";
			cout<<endl;
		}else{	
			for(int i=0;i<=n-1;i++)d[i]=query(i,i);
			for(int i=0;i<=n-1;i++){
				if(d[i]==1){
					res=i;
					break;
				}
			}
			int ks=0,lst=d[res],l=res,r=res,pl=l,pr=r,flag=0;
			ans[res]=0;
			while(l||r<n-1){
				flag=0;
				while(1){
					if(l==0)break;
					ks=query(--l,r);					
					bj[lst]=1;
					if(ks!=lst){
						ans[l]=lst;
						lst=ks;
						flag=1;
						break;
					}
				}
				if(!flag)l=pl,r=pr;
				else pl=l,pr=r;
				flag=0;
				while(1){
					if(r==n-1)break;
					ks=query(l,++r);
					bj[lst]=1;
					if(ks!=lst){
						ans[r]=lst;
						lst=ks;
						flag=1;
						break;
					}
				}
				if(!flag)l=pl,r=pr;
				else pl=l,pr=r;
			}
			int cnt=0;
			for(int i=0;i<=n-1;i++){
				if(ans[i]==0&&i!=res){
					while(bj[++cnt]);
					ans[i]=cnt;
				}
			}
			for(int i=0;i<=n-1;i++)cout<<ans[i]<<" ";
			cout<<endl;
		}
	}
}


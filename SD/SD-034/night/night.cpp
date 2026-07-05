#include<bits/stdc++.h>
using namespace std;
int id,T,n,m,a[505],b[505],p[505],t[505],t1[505],p1[505];
bool flag;
int dfs(int x,int y){//O(10) dfs(x,y)==0是最后甩在了左边 
	if(x==1&&y==1)
		return -1;
	if(x==1&&y==0)
		return 0;
	if(y==1&&x==0)
		return 1;
	if(x>1){
		return dfs(x%2,y+x/2);
	}
	return dfs(x+y/2,y%2);
}
void print(int x,int y){
	if(x==1&&y==0)
		return;
	if(x==0&&y==1)
		return;
	if(x>1){
		for(int i=1;i<=x/2;i++)
			printf("1 ");
		print(x%2,y+x/2);
		return;
	}
	for(int i=1;i<=y/2;i++)
		printf("2 ");
	print(x+y/2,y%2);
	return;
	
}
void printff(int x,int id){
	if(x==1)
		return;
	if(id==1){
		printf("2 ");
		printff(x-1,0);
	}else{
		printf("1 ");
		printff(x-1,1);
	}
}
map<int,int>ff,ff1;
vector<int>tu[505],tu1[505];
int vis[505];
void dfs1(int s,int k,int fff){//fff个向左然后现在k-1个s位置 
	if(n-s+1<m-k+1)
		return; 
	if(k==fff+1){
		if(n-s+1<m-fff)
			return;
		if(n-s+1==m-fff){
			int id=s;
			bool flag1=0;
			for(int i=1;i<=m-fff;i++){
				if(b[i]!=a[id]){
					flag1=1;
					break;
				}
			}
			if(flag1)
				return;
			flag=1;
			puts("Yes");
			for(int i=1;i<=fff;i++)
				print(vis[i]-vis[i-1],0);
			putchar('\n');
		}else{
			int kkk=n-s+2-m+fff;
			if(dfs(kkk,0)==0){
				if((p[s+kkk-1]^p[s-1])==b[1]){
					int id=s+kkk;
					bool flag1=0;
					for(int i=2;i<=m-fff;i++){
						if(b[i]!=a[id]){
							flag1=1;
							break;
						}
					}
					if(flag1)
						return;
					flag=1;
					puts("Yes"); 
					for(int i=1;i<=fff;i++)
						print(vis[i]-vis[i-1],0);
					print(kkk,0);
					putchar('\n');
				}
			}
		}
		return;
	}
	if(flag)
		return;
	int ssf=ff[(b[m-fff+k]^p[s-1])];
	for(int i=0;i<tu[ssf].size();i++){
		int j=tu[ssf][i];
		if(j<=s)
			continue;
		if(j>n)
			continue;
		int pp=dfs(j-s+1,0);
		if(pp==1){
			vis[k]=j; 
			dfs1(j+1,k+1,fff);
			if(flag)
				return; 
		}
	}
}
void dfs2(int s,int k,int fff){//fff个向左然后现在k-1个s位置 
	if(s<m-k+1)
		return; 
	if(k==fff+1){
		if(s<m-fff)
			return;
		if(s==m-fff){
			int id=fff+1;
			bool flag1=0;
			for(int i=1;i<=m-fff;i++)
				if(a[i]!=b[id]){
					flag1=1;
					break;
				}
			if(flag1)
				return;
			flag=1;
			puts("Yes");
			print(0,n-vis[1]+1);
			for(int i=2;i<=fff;i++)
				print(0,vis[i-1]-vis[i]+1);
			putchar('\n');
		}else{
			int kkk=s-m+fff+1;
			if(dfs(0,kkk)==1){
				if((p1[s-kkk+1]^p1[s+1])==b[m]){
					int id=fff+1;
					bool flag1=0;
					for(int i=1;i<=m-fff-1;i++)
						if(a[i]!=b[id]){
							flag1=1;
							break;
						}
					if(flag1)
						return;
					flag=1;
					puts("Yes");
					print(0,n-vis[1]+1);
					for(int i=2;i<=fff;i++)
						print(0,vis[i-1]-vis[i]+1);
					print(0,kkk);
				}
			}
		}
		return;
	}
	if(flag)
		return;
	int ssf=ff1[(b[k]^p1[s+1])];
	for(int i=0;i<tu1[ssf].size();i++){
		int j=tu1[ssf][i];
		if(j>=s)
			continue;
			if(j>n)
				continue; 
		int pp=dfs(s-j+1,0);
		if(pp==0){
			dfs2(j-1,k+1,fff);
			if(flag)
				return; 
		}
	}
}
void dfs3(int s,int k,int fff,int psf){//fff个向左然后现在k-1个s位置 
	if(s-psf+1<m-k+1)
		return;
	if(k==2){
		if(vis[1]>=psf)
			return;
	}
	if(k==fff+1){
		if(s-psf+1<m-fff)
			return;
		if(s-psf+1==m-fff){
			int id=fff+1;
			bool flag1=0;
			for(int i=1;i<=m-fff;i++)
				if(a[i+psf-1]!=b[id]){
					flag1=1;
					break;
				}
			if(flag1)
				return;
			flag=1;
			puts("Yes");
			print(0,n-vis[1]+1+psf-1);
			for(int i=2;i<=fff;i++)
				print(0,vis[i-1]-vis[i]+1);
			putchar('\n');
		}else{
			int kkk=s-m+fff+1-psf+1;
			if(dfs(0,kkk)==1){
				if((p1[s-kkk+1]^p1[s+1])==b[m]){
					int id=fff+1;
					bool flag1=0;
					for(int i=1;i<=m-fff-1;i++)
						if(a[i+psf-1]!=b[id]){
							flag1=1;
							break;
						}
					if(flag1)
						return;
					flag=1;
					puts("Yes");
					print(0,n-vis[1]+1+psf-1);
					for(int i=2;i<=fff;i++)
						print(0,vis[i-1]-vis[i]+1);
					print(0,kkk);
				}
			}
		}
		return;
	}
	if(flag)
		return;
	int ssf=ff1[(b[k]^p1[s+1])];
	for(int i=0;i<tu1[ssf].size();i++){
		int j=tu1[ssf][i];
		if(j>=s)
			continue;
		int pp=dfs(s-j+1-psf+1,0);
		if(pp==0){
			dfs3(j-1,k+1,fff,psf);
			if(flag)
				return; 
		}
	}
}

void dfs4(int s,int k,int fff,int psf){//fff个向左然后现在k-1个s位置 
	if(n-s+1+psf-1<m-k+1)
		return;
	if(k==fff+1){
		if(n-s+1+psf-1<m-fff)
			return;
		if(n-s+1+psf-1==m-fff){
			int id=s+psf-1;
			bool flag1=0;
			for(int i=1;i<=m-fff;i++){
				if(b[i]!=a[id]){
					flag1=1;
					break;
				}
			}
			if(flag1)
				return;
			flag=1;
			puts("Yes");
			for(int i=1;i<=fff;i++)
				print(vis[i]-vis[i-1],0);
			putchar('\n');
		}else{
			int kkk=n-s+2-m+fff+psf-1;
			if(dfs(kkk,0)==0){
				if((p[s+kkk-1]^p[s-1])==b[1]){
					int id=s+kkk;
					bool flag1=0;
					for(int i=2;i<=m-fff;i++){
						if(b[i]!=a[id+psf-1]){
							flag1=1;
							break;
						}
					}
					if(flag1)
						return;
					flag=1;
					puts("Yes"); 
					for(int i=1;i<=fff;i++)
						print(vis[i]-vis[i-1],0);
					print(kkk,0);
					putchar('\n');
				}
			}
		}
		return;
	}
	if(flag)
		return;
	int ssf=ff[(b[m-fff+k]^p[s-1])];
	for(int i=0;i<tu[ssf].size();i++){
		int j=tu[ssf][i];
		if(j<=s)
			continue;
		if(j>n)
			continue;
		int pp=dfs(j-s+1,0);
		if(pp==1){
			vis[k]=j; 
			dfs1(j+1,k+1,fff);
			if(flag)
				return; 
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&id,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
			a[i+n]=a[i];
		}
		for(int i=1;i<=m;i++)
			scanf("%d",&b[i]);
		p[0]=0;
		p1[n+1]=0;
		for(int i=1;i<=n+n;i++){
			p[i]=p[i-1]^a[i];
			t[i]=p[i];
		}
		for(int i=n+n;i>=1;i--){
			p1[i]=p1[i+1]^a[i];
			t1[i]=p1[i];
		}
		ff.clear();
		ff1.clear();
		sort(t1+1,t1+1+n);
		sort(t+1,t+1+n);
		for(int i=1;i<=n;i++)
			ff1[t1[i]]=i;
		for(int i=1;i<=n;i++)
			ff[t[i]]=i;
		if(n==m){
			bool flag=0;
			for(int i=1;i<=n;i++)
				if(a[i]!=b[i]){
					flag=1;
					break;
				}
			if(flag){
				puts("No");
				continue;
			}else{
				printf("Yes\n\n");
				continue;
			}
		}
		if(m==1){
			int x=0;
			for(int i=1;i<=n;i++)
				x=x^a[i];
			if(x==b[1]){
				printf("Yes\n1 ");
				printff(n-2,1);
				printf("\n");
				continue;
			}else{
				puts("No");
				continue;
			}
		}
		if(dfs(n-m+1,0)!=-1){
			int t=dfs(n-m+1,0);
			if(t==0){
				bool flag1=0,flag2=0,flag3=0,flag4=0;
				for(int i=m;i>=2;i--){
					if(b[i]!=a[n-i+m])
						flag1=1;
				}
				for(int i=1;i<=m-1;i++)
					if(b[i+1]!=a[i])
						flag2=1;
				if(p[n-m+1]!=b[1])
					flag3=1;
				if((p[n]^p[m-1])!=b[1])
					flag4=1;
				if(flag1==0&&flag3==0){
					puts("Yes");
					print(n-m+1,0);
					putchar('\n');
					continue;
				}
				if(flag2==0&&flag4==0){
					puts("Yes");
					print(0,n-m+1);
					putchar('\n');
					continue;
				}
			}else{
				bool flag1=0,flag2=0,flag3=0,flag4=0;
				for(int i=m;i>=2;i--)
					if(b[i-1]!=a[n-i+m])
						flag1=1;
				for(int i=1;i<=m-1;i++)
					if(b[i]!=a[i])
						flag2=1;
				if(p[n-m+1]!=b[m])
					flag3=1;
				if((p[n]^p[m-1])!=b[m])
					flag4=1;
				if(flag1==0&&flag3==0){
					puts("Yes");
					print(n-m+1,0);
					putchar('\n');
					continue;
				}
				if(flag2==0&&flag4==0){
					puts("Yes");
					print(0,n-m+1);
					putchar('\n');
					continue;
				}
			}
		}
		flag=0;
		for(int i=1;i<=n;i++){
			if(n-i-m+2<=1)
				break;
			int t1=dfs(i,0),t2=dfs(0,n-i-m+2);
			if(t1==-1||t2==-1)
				continue;
			if(t1==1&&t2==0)
				continue;
			int x1=p[i],x2=p[n]^p[n-m-i+1];
			if(t1==1&&t2==1){
				if(x1==p[m]&&x2==p[m-1]){
					int id=1;
					bool flag1=0;
					for(int j=i+1;j<=n-m-i+2;j++){
						if(b[id]!=a[j]){
							flag1=1;
							break;
						}
						id++;
					}
					if(!flag1){
						puts("Yes");
						print(0,n-m-i+2);
						print(i,0);
						flag=1;
						break;
					}
				}else if(x1==p[m-1]&&x2==p[m]){
					int id=1;
					bool flag1=0;
					for(int j=i+1;j<=n-m-i+2;j++){
						if(b[id]!=a[j]){
							flag1=1;
							break;
						}
						id++;
					}
					if(!flag1){
						puts("Yes");
						print(i,0);
						print(0,n-m-i+2);
						flag=1;
						break;
					}
				}
			}
			if(t1==0&&t2==0){
				int id=3;
				bool flag1=0;
				for(int j=i+1;j<=n-m-i+2;j++){
					if(b[id]!=a[j]){
						flag1=1;
						break;
					}
					id++;
				}
				if(flag1)
					continue;
				if(x1==p[1]&&x2==p[2]){
					puts("Yes");
					print(0,n-m-i+2);
					print(i,0);
					flag=1;
					break;
				}else if(x1==p[2]&&x2==p[1]){
					puts("Yes");
					print(i,0);
					print(0,n-m-i+2);
					flag=1;
					break;
				}
			}
			if(t1==0&&t2==1){
				int id=2;
				bool flag1=0;
				for(int j=i+1;j<=n-m-i+2;j++){
					if(b[id]!=a[j]){
						flag1=1;
						break;
					}
					id++;
				}
				if(flag1)
					continue;
				if(x1==p[1]&&x2==p[m]){
					puts("Yes");
					print(i,0);
					print(0,n-m-i+2);
					flag=1;
					break;
				}
			}
		}
		if(flag)
			continue;
		for(int i=1;i<=n;i++){
			vector<int>ttt;
			swap(tu[i],ttt);
		}
		for(int i=1;i<=n;i++){
			vector<int>ttt;
			swap(tu1[i],ttt);
		}
		for(int i=1;i<=n;i++)
			tu[ff[p[i]]].push_back(i);
		for(int i=1;i<=n;i++)
			tu1[ff1[p1[i]]].push_back(i);
		for(int i=1;i<=m;i++){//i个块向右边 
			dfs1(1,1,i);
			if(flag)
				break;
			dfs2(n,1,i); 
			if(flag)
				break;
		}
		if(flag)	
			continue;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){//i个块向右边
				dfs4(i,1,j,i);
				if(flag)
					break;
				dfs3(i+n,1,j,i); 
				if(flag)
					break;
			}
		}
		puts("No");		
	}
	return 0;
}
/*
0 1
7 5
6 3 3 0 7 5 2
0 7 7 5 3
*/

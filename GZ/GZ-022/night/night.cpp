//GZ-022 北京师范大学贵阳附属中学 罗思妤 
#include <bits/stdc++.h>
using namespace std;
int C,T,n,m,t,l,s;
string a,b,c;
bool k=0;
int f (char x,char y){
	l=int(x-48),s=int(y-48);
	return l^s;
}
void dfs (string x,string y,int z){
	if (k){
		return ;
	}
	if (z==m){
		if (b==x){
			k=1;
			printf ("Yes\n");
			for (int i=0;i<y.size();i++){
				printf ("%d ",int(y[i]-48));
			} 
			printf ("\n");
		}
		return ;
	}
	for (int j=1;j<=2;j++){
		if (k){
			return ;
		} 
		if (j==1){
			c="";
			for (int i=2;i<x.size();i++){
				c+=x[i];
			}
			c+=char(f(x[0],x[1])+48);
			dfs (c,y+'1',z-1);
		}else{
			c="";
			for (int i=0;i<x.size()-2;i++){
				c+=x[i];
			}
			c=char(f(x[x.size()-1],x[x.size()-2])+48)+c;
			dfs (c,y+'2',z-1);
		}
	}
}
int main(){
	freopen ("night.in","r",stdin);
	freopen ("night.out","w",stdout);
	scanf ("%d%d",&C,&T);
	while (T--){
		k=0,a=b="";
		scanf ("%d%d",&n,&m);
		for (int i=1;i<=n;i++){
			scanf ("%d",&t);
			a+=char(t+48);
		} 
		for (int i=1;i<=m;i++){
			scanf ("%d",&t);
			b+=char(t+48);
		} 
		if (a==b){
			printf ("Yes\n\n");
			continue;
		}else if (n==m){
			printf ("No\n");
			continue;
		}
		dfs (a,"",n);
		if (!k){
			printf ("No\n");
		}
	}
	fclose (stdin);
	fclose (stdout);
	return 0;
}

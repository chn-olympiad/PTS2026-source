//GZ-022 北京师范大学贵阳附属中学 罗思妤 
#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int C,n,m,u,v,s,t,ox,oy,r,k,top,ls,ly,cnt;
bool b[N];
string sy,js;
struct Node{
	int c,d;
}l[N];
bool cmp (Node x,Node y){
	return x.d>y.d;
}
map <string,int> mymap;
map <string,string> mymap2;
map <string,bool> mymap3;
int dfs (int x,string y,int z){
	y+=char (x+48);
	b[x]=0;
	int ans=1;
	for (int i=1;i<=n;i++){
		sy=char (x+48);
		sy+="-";
		sy+=char (i+48);
		if (mymap3[sy] && b[i]){
			b[i]=0;
			ans+=dfs(i,y,z);
		}
		sy=char (i+48);
		sy+="-";
		sy+=char (x+48);
		if (mymap3[sy] && b[i]){
			b[i]=0;
			ans+=dfs(i,y,z);
		}
	}
	l[++top].c=x;
	l[top].d=ans;
	sy=char(z+48);
	sy+=' ';
	sy+=char(x+48);
	mymap2[sy]=y;
	return ans;
}
int main(){
	freopen ("industry.in","r",stdin);
	freopen ("industry.out","w",stdout);
	scanf ("%d%d",&C,&n);
	for (int i=1;i<n;i++){
		scanf ("%d%d",&u,&v);
		sy=char (u+48);
		sy+="-";
		sy+=char (v+48);
		mymap3[sy]=1;
	}
	for (int i=1;i<=n;i++){
		top=ls=ly=0;
		memset (b,1,sizeof(b));
		memset (l,0,sizeof(l));
		dfs(i,"",i);
		sort (l+1,l+1+top,cmp);
		for (int j=1;j<=top;j++){
			if (l[j].d!=ls){
				ly++;
				ls=l[j].d;
			}
			sy=char (i+48);
			sy+=char (l[j].c+48);
			mymap[sy]=ly;
		}
	}
	scanf ("%d",&m);
	for (int i=1;i<=m;i++){
		scanf ("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if (!ox && !oy){
			sy=char (s+48);
			sy+=char (t+48);
			if (mymap[sy]<=r){
				printf ("1\n");
			}else{
				printf ("0\n");
			}
		}else if (!ox && oy){
			sy=char (s+48);
			sy+=' ';
			sy+=char (t+48);
			cnt=0;
			for (int j=0;j<mymap2[sy].size();j++){
				js=char (s+48);
				js+=mymap2[sy][j];
				if (mymap[js]<=r){
					cnt++;
				}
			}
			printf ("%d\n",cnt);
		}else if (ox && !oy){
			sy=char (s+48);
			sy+=' ';
			sy+=char (t+48);
			cnt=0;
			for (int j=0;j<mymap2[sy].size();j++){
				js=mymap2[sy][j];
				js+=char (t+48);
				if (mymap[js]<=r){
					cnt++;
				}
			}
			printf ("%d\n",cnt);
		}else{
			sy=char (s+48);
			sy+=' ';
			sy+=char (t+48);
			cnt=0;
			for (int j=0;j<mymap2[sy].size();j++){
				for (int k=j;k<mymap2[sy].size();k++){
					js=mymap2[sy][j];
					js+=mymap2[sy][k];
					if (mymap[js]<=r){
						cnt++;
					}
					if (k!=j){
						js=mymap2[sy][k];
						js+=mymap2[sy][j];
						if (mymap[js]<=r){
							cnt++;
						}
					}
				}
			}
			printf ("%d\n",cnt);
		}
	}
	fclose (stdin);
	fclose (stdout);
	return 0;
}

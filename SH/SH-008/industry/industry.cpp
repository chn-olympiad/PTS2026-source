#include<bits/stdc++.h>
using namespace std;

int cid,n,q,mdep[100005],dep[100005],fath[100005],c[100005],rnk[100005],sum[100005],pt1;
int stk[2005][2005],pt[2005],ans[2005][2005];
vector<int>mp[100005];

int ff(int x,int y,int rot){
	if(x==y)return 1;
	return 2+(x!=rot&&y!=rot);
}

void dfs(int x,int fa){
	mdep[x]=0;fath[x]=fa;
	for(auto y:mp[x])if(y!=fa){
		dfs(y,x);mdep[x]=max(mdep[x],mdep[y]+1);
	}
	c[x]=x;
}

void dfs2(int x,int fa){
	dep[x]=dep[fa]+1;fath[x]=fa;
	for(auto y:mp[x])if(y!=fa)dfs2(y,x);
	c[x]=x;
}

bool cmp(int x,int y){return mdep[x]<mdep[y];}

bool cmp2(int x,int y){
	for(int i=1;i<=min(pt[x],pt[y]);i++)if(stk[x][i]!=stk[y][i])return stk[x][i]<stk[y][i];
	return pt[x]<pt[y];
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>cid>>n;
	for(int i=1;i<n;i++){
		int x,y;cin>>x>>y;
		mp[x].push_back(y);mp[y].push_back(x);
	}
	if(cid==1){
		int rot;
		for(int i=1;i<=n;i++)if(mp[i].size()==n-1)rot=i;
		cin>>q;
		while(q--){
			int x,y,A,B,v,cnt=0;cin>>x>>y>>A>>B>>v;
			vector<int>V1,V2;
			if(x==y){V1.push_back(x);V2.push_back(y);}
			else{
				if(A){
					V1.push_back(x);V1.push_back(y);
					if(x!=rot&&y!=rot)V1.push_back(rot);
				}
				else V1.push_back(x);
				if(B){
					V2.push_back(x);V2.push_back(y);
					if(x!=rot&&y!=rot)V2.push_back(rot);
				}
				else V2.push_back(y);
			}
			for(auto uu:V1)for(auto we:V2)cnt+=(ff(uu,we,rot)<=v);
			cout<<cnt<<'\n';
		}
		return 0;
	}
	if(cid==2){
		dfs2(1,1);
		cin>>q;
		while(q--){
			int x,y,A,B,v,cnt=0;cin>>x>>y>>A>>B>>v;
			vector<int>V1,V2;
			if(A){
				int xx=x,yy=y;
				while(1){
					if(xx==yy){V1.push_back(xx);break;}
					if(dep[xx]>dep[yy])swap(xx,yy);
					V1.push_back(yy);yy=fath[yy];
				}
			}
			else V1.push_back(x);
			if(B){
				int xx=x,yy=y;
				while(1){
					if(xx==yy){V2.push_back(xx);break;}
					if(dep[xx]>dep[yy])swap(xx,yy);
					V2.push_back(yy);yy=fath[yy];
				}
			}
			else V2.push_back(y);
			for(auto uu:V1)for(auto we:V2)cnt+=(uu==we);
			cout<<cnt<<'\n';
		}
		return 0;
	}
	if(n<=2000){
		for(int i=1;i<=n;i++){
			dfs(i,i);sort(c+1,c+n+1,cmp);
			for(int j=1;j<=n;){
				int l=j,r,rem=mdep[c[j]];
				while(j<=n&&mdep[c[j]]==rem){
					int x=c[j++];
					for(auto y:mp[x])if(y!=fath[x]){
						stk[x][++pt[x]]=-rnk[y];
					}
					sort(&stk[x][1],&stk[x][pt[x]+1]);
					for(int k=1;k<=pt[x];k++)stk[x][k]*=-1;
				}
				r=j;sort(c+l,c+r,cmp2);
				for(int k=l;k<r;k++){
					int x=c[k];
					if(k==l||cmp2(c[k-1],x))rnk[x]=++pt1;
					else rnk[x]=rnk[c[k-1]];
				}
			}
			for(int j=1;j<=n;j++)sum[rnk[j]]++;
			for(int j=1;j<=n;j++)sum[j]+=sum[j-1];
			for(int j=1;j<=n;j++)ans[i][j]=n-sum[rnk[j]]+1;
			for(int j=1;j<=n;j++){
				sum[j]=pt[j]=0;
			}
			pt1=0;
		}
		cin>>q;
		while(q--){
			int x,y,A,B,v;cin>>x>>y>>A>>B>>v;
			cout<<(ans[x][y]<=v)<<'\n';
		}
		return 0;
	}
	return 0;
}

/*
00
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/

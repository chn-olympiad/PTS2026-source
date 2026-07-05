//GZ-032 ¹óÑôÒ»ÖÐ Ñî¾ûº­
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=1e5+10;
int c;
int n,m,tot,head[N],d[N],mx[N],lv[2005][2005],dep[N],gf[N];
struct qp{
	int to,ne;
}e[N<<1];
void add(int u,int v){
	e[++tot]={v,head[u]};
	head[u]=tot;
}
void dfs(int u,int fa){
	//cout<<u<<" "<<fa<<endl;
	for(int i=head[u];i;i=e[i].ne){
		int v=e[i].to;
		if(v==fa)	continue;
		//cout<<"down:"<<u<<" "<<v<<endl;
		dfs(v,u);
		dep[u]=max(dep[v]+1,dep[u]);
		mx[u]=max(mx[u],mx[v]+1);
	}
	for(int i=0;i<=dep[u];i++)	lv[u][i]=0;
	if(!dep[u])	lv[u][0]=1;
	for(int i=head[u];i;i=e[i].ne){
		int v=e[i].to;
		if(v==fa)	continue;
		//cout<<v<<endl;
		for(int i=0;i<=mx[v];i++)	lv[u][i+1]+=lv[v][i],lv[u][i]+=lv[v][i];
	}
//	cout<<u<<":"<<endl;
//	for(int i=mx[u];i>=0;i--)	cout<<lv[u][i]<<" ";
//	cout<<endl;
}
int cmp(int a,int b){
	//cout<<a<<" "<<b<<":"<<endl;
	if(mx[a]>mx[b])	return 1;
	else if(mx[a]<mx[b])	return 0;
	for(int i=mx[a];i>=0;i--){
		//cout<<i<<" ";
		if(lv[a][i]>lv[b][i])	return 1;
		else if(lv[a][i]<lv[b][i])	return 0;
	}
	//cout<<endl;
	return 0;
}
//void worka(){
//	cin>>n>>m;
//	for(int i=1;i<n;i++){
//		int u,v;
//		cin>>u>>v;
//	}
//	while(m--){
//		int s,t,ox,oy,r;
//		cin>>s>>t>>ox>>oy>>r;
//		if(ox==0){
//			if(s==1){
//				if(oy==0){
//					if(t==1)
//						cout<<(r>=1)<<endl;
//					else
//						cout<<(r>=2)<<endl;
//				}
//				else{
//					if(t==1){
//						if(r>=1)	cout<<1<<endl;
//						else	cout<<0<<endl;
//					}
//					else{
//						if(r<1)	cout<<0<<endl;
//						else if(r==1)	cout<<1<<endl;
//						else	cout<<2<<endl;
//					}
//				}
//			}
//			else{
//				if(oy==0){
//					if(t==1){
//						if(r<1)	cout<<0<<endl;
//						else if(r==1)	cout<<1<<endl;
//						else	cout<<2<<endl;
//					}
//					else{
//						if(r<1)	cout<<0<<endl;
//						else if(r==1)	cout<<1<<endl;
//						else if(r>2)	cout<<2<<endl;
//					}
//				}
//				else{
//					if(t==1){
//						if(r<1)	cout<<0<<endl;
//						else if(r==1)	cout<<1<<endl;
//						else	cout<<2<<endl;
//					}
//					else{
//						if(r<1)	cout<<0<<endl;
//						else if(r==1)	cout<<1<<endl;
//						else if(r==2)	cout<<2<<endl;
//						else	cout<<3<<endl;
//					}
//				}
//			}
//		}
//		else{
//			int ans=0;
//			if((s==1 || t==1) || (s!=t)){
//				if(oy==0){
//					if(t==1)
//						ans+=(r>=1);
//					else
//						ans+=(r>=2);
//				}
//				else{
//					if(t==1){
//						if(r>=1)	ans++;
//						else	ans+=0;
//					}
//					else{
//						if(r<1)	ans+=0;
//						else if(r==1)	ans++;
//						else	ans+=2;
//					}
//				}
//			}
//			else{
//				if(oy==0){
//					if(t==1){
//						if(r<1)	s+=0
//						else if(r==1)	s++;
//						else	s+=2;
//					}
//					else{
//						if(r<1)	s+=0;
//						else if(r==1)	s++;
//						else if(r>2)	s+=2;
//					}
//				}
//				else{
//					if(t==1){
//						if(r<1)	s+=0;
//						else if(r==1)	s++;
//						else	s+=2;
//					}
//					else{
//						if(r<1)	s+=0;
//						else if(r==1)	s++;
//						else if(r==2)	s+=2;
//						else	s+=3;
//					}
//				}
//			}
//		}
//	}
//}
//void getsdep(int u,int fa){
//	gf[u]=fa;
//	dep[u]=dep[fa]+1;
//	for(int i=head[u];i;i=e[i].ne){
//		int v=e[i].to;
//		if(v==fa)	continue;
//		dfs(v,u);
//	}
//}
int xo[N],cntx,yo[N],cnty;
int main(){
	freopen("industry4.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	//if(c==1)	worka();
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		//cout<<u<<" "<<v<<endl;
		add(u,v);
		add(v,u);
	}
	//getsdep(1,0);
	cin>>m;
	while(m--){
		memset(dep,0,sizeof dep);
		memset(mx,0,sizeof mx);
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(!ox && !oy){
			dfs(s,0);
			//cout<<"dfsfin"<<endl;
			int sum=1;
			for(int i=1;i<=n && sum<=r;i++)
				sum+=cmp(i,t);
			if(sum>r)	cout<<0<<endl;
			else	cout<<1<<endl;
		}
//		else{
//			int u=s,v=t;
//			while(u!=v){
//				if(dep[u]<dep[v])	swap(u,v);
//				if(ox)	xo[++cntx]=u;
//				if(oy)	yo[++cnty]=u;
//				x=gf[u];
//			}
//			if(ox)	xo[++cntx]=u;
//			if(oy)	yo[++cnty]=u;
//			for(int i=1;i<=cntx;i++)
//		}
	}
	return 0;
}


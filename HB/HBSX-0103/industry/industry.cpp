#include<bits/stdc++.h>
using namespace std;
int n;
int c;
int t;
int head[100005];
int exc[100005];
struct node{
	int next;
	int to;
};
node p[200005];
int cnt;
bool cmp(pair<int,int>a,pair<int,int> b){
	return a.first<b.first;
}
void add(int a,int b){
	cnt++;
	p[cnt].to=b;
	p[cnt].next=head[a];
	head[a]=cnt;
}
int f[100005];
pair<int,int> hav[100005][15];
bool vis[100005];
struct yde{
	int now;
	queue<int> walk;
};
queue<yde> q;
bool v[100005];
void bfs(int st,int end){
	while(!q.empty())
	q.pop();
	memset(v,0,sizeof(v));
	yde r;
	r.now=st;
	q.push(r);
	while(!q.empty()){
		yde h=q.front();
		q.pop();
		int u=head[h.now];
		while(u!=-1){
			if(v[p[u].to])
			{
				u=p[u].next;
				continue;
			}
			v[p[u].to]=true;
			yde llh=h;
			llh.now=p[u].to;
			llh.walk.push(p[u].to);
			q.push(llh);
			v[p[u].to]=false;
			u=p[u].next;
		}
		if(h.now==end){
			while(!h.walk.empty()){
				exc[++exc[0]]=h.walk.front();
				h.walk.pop();
			}
			return;
		}
	}
}
int bsc(int now,int num){//er_fen
	int l=1;
	int r=hav[now][0].first;
	if(hav[now][hav[now][0].first].first<num)
	return hav[now][0].first+1;
	while(l<=r){
		int mid=(l+r)/2;
		if(hav[now][mid].first>num)
		r=mid-1;
		else if(hav[now][mid].first==num){
			return mid;
		}else{
			l=mid+1;
		}
	}
	return -1;
}
void start(int now){//chu_shi_hua_mei_ge_dian_de_shu_zhi
	int u=head[now];
	bool leaf=true;
	while(u!=-1){
		if(vis[p[u].to]){
			u=p[u].next;
			continue;
		}
		leaf=false;
		vis[p[u].to]=true;
		f[p[u].to]=now;
		start(p[u].to);
		for(int i=1;i<=hav[p[u].to][0].first;i++){
			int bac=bsc(now,hav[p[u].to][i].first*hav[p[u].to][i].second);//*******
			if(bac==-1){
				hav[now][0].first++;
				hav[now][hav[now][0].first].first=hav[p[u].to][i].first*hav[p[u].to][i].second;
				hav[now][hav[now][0].first].second=1;
				sort(hav[now]+1,hav[now]+hav[now][0].first+1,cmp);
				continue;
			}
			hav[now][0].first=max(hav[now][0].first,bac);
			hav[now][bac].first=hav[p[u].to][i].first*hav[p[u].to][i].second;//*******
			hav[now][bac].second++;
		}
		vis[p[u].to]=false;
		u=p[u].next;
	}
	if(leaf){
		hav[now][0].first=1;
		hav[now][1].first=1;
		hav[now][1].second=1;
		return;
	}
}
struct nde{
	pair<int,int> num[15];
};
bool pcm(nde a,nde b){
	int l=a.num[0].first;
	int r=b.num[0].first;
	while(l>0||r>0){
		if(a.num[l].first!=b.num[r].first)
		return a.num[l].first>b.num[r].first;
		int pl=min(a.num[l].second,b.num[r].second);
		a.num[l].second-=pl;
		b.num[r].second-=pl;
		if(a.num[l].second==0)
		l--;
		if(b.num[r].second==0)
		r--;
	}
	return true;
}
nde son[100005];
nde che[100005];
int bscn(int num,nde a){//er_fen
	int l=1;
	int r=a.num[0].first;
	if(a.num[a.num[0].first].first<num)
	return a.num[0].first+1;
	while(l<=r){
		int mid=(l+r)/2;
		if(a.num[mid].first>num)
		r=mid-1;
		else if(a.num[mid].first==num){
			return mid;
		}else{
			l=mid+1;
		}
	}
	return -1;
}

nde dfs(int now,nde bsp,int fro){
	nde r,urr;
	memset(r.num,0,sizeof(r));
	memset(urr.num,0,sizeof(urr.num));
	r.num[0].first=hav[now][0].first;
	for(int i=1;i<=hav[now][0].first;i++){
		r.num[i].first=hav[now][i].first;
		r.num[i].second=hav[now][i].second;
	}
	if(f[now]!=-1){
		urr=dfs(f[now],r,fro);
		if(now==fro){
			son[1]=urr;
		}
		for(int i=1;i<=exc[0];i++){
			if(exc[i]==now){
				che[i]=urr;
				break;
			}
		}
	}
	for(int i=1;i<=bsp.num[0].first;i++){
		int ret=bscn(bsp.num[i].first*bsp.num[i].second,r);
		r.num[ret].second--;
		if(r.num[ret].second==0){
			swap(r.num[ret],r.num[r.num[0].first]);
			r.num[0].first--;
			sort(r.num+1,r.num+r.num[0].first+1,cmp);
		}
	}
	for(int i=1;i<=urr.num[0].first;i++){
		int bac=bscn(urr.num[i].first*urr.num[i].second,r);
		if(bac==-1){
			r.num[0].first++;
			r.num[r.num[0].first].first=urr.num[i].first*urr.num[i].second;
			r.num[r.num[0].first].second=1;
			sort(r.num+1,r.num+r.num[0].first+1,cmp);
			continue;
		}
		r.num[0].first=max(r.num[0].first,bac);
		r.num[bac].first=urr.num[i].first*urr.num[i].second;
		r.num[bac].second++;
	}
	if(r.num[0].first==0){
		r.num[0].first=1;
		r.num[1].first=1;
		r.num[1].second=1;
	}
	return r;
}
int main(){
freopen("industry.in","r",stdin);
freopen("industry.out","w",stdout);
	cin>>c>>n;
	memset(head,-1,sizeof(head));
	memset(f,-1,sizeof(-1));
	for(int i=1;i<n;i++){
		int a,b;
		cin>>a>>b;
		add(a,b);
		add(b,a);
	}
	vis[1]=true;
	start(1);
	cin>>t;
	while(t--){
		memset(exc,0,sizeof(exc));
		int a,b,c,d,e;
		cin>>a>>b>>c>>d>>e;
		if(e==1){
			cout<<1<<endl;
			continue;
		}
		memset(vis,0,sizeof(vis));
		if(c==1||d==1){
			bfs(a,b);
		}
		else{
			exc[0]=1;
			exc[1]=b;
		}
		int ans;
		ans=0;
		if(c==0){
			nde faa;
			memset(faa.num,0,sizeof(faa.num));
			dfs(a,faa,a);
			int u=head[a];
			int len=1;
			while(u!=-1){
				if(p[u].to==f[a]){
					u=p[u].next;
					continue;
				}
				len++;
				son[len].num[0].first=hav[p[u].to][0].first;
				for(int i=1;i<=son[len].num[0].first;i++){
					son[len].num[i]=hav[p[u].to][i];
				}
				u=p[u].next;
			}
			sort(son+1,son+len+1,pcm);
			nde h=son[e];
			for(int i=1;i<=exc[0];i++){
				if(che[i].num[0].first==0){
					che[i].num[0].first=hav[exc[i]][0].first;
					for(int i=1;i<=hav[exc[i]][0].first;i++){
						che[i].num[i]=hav[exc[i]][i];
					}
				}
			}
			sort(che+1,che+exc[0]+1,pcm);
			for(int i=1;i<=exc[0];i++){
				if(pcm(che[i],h)){
					ans++;
				}else{
					break;
				}
			}
			cout<<ans<<endl;
		}else{
			for(int iop=1;iop<=exc[0];iop++){
				nde faa;
				memset(faa.num,0,sizeof(faa.num));
				a=exc[iop];
				dfs(a,faa,a);
				int u=head[a];
				int len=1;
				while(u!=-1){
					if(p[u].to==f[a]){
						u=p[u].next;
						continue;
					}
					len++;
					son[len].num[0].first=hav[p[u].to][0].first;
					for(int i=1;i<=son[len].num[0].first;i++){
						son[len].num[i]=hav[p[u].to][i];
					}
					u=p[u].next;
				}
				sort(son+1,son+len+1,pcm);
				nde h=son[e];
				for(int i=1;i<=exc[0];i++){
					if(che[i].num[0].first==0){
						che[i].num[0].first=hav[exc[i]][0].first;
						for(int i=1;i<=hav[exc[i]][0].first;i++){
							che[i].num[i]=hav[exc[i]][i];
						}
					}
				}
				sort(che+1,che+exc[0]+1,pcm);
				for(int i=1;i<=exc[0];i++){
					if(pcm(che[i],h)){
						ans++;
					}else{
						break;
					}
				}
			}
			cout<<ans<<endl;
		}
	}
	return 0;
}

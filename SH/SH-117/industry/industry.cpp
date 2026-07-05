#include<cstdio>
#include<cctype>
#include<utility>
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,mxs,fo),p1==p2)?EOF:*p1++)
#define pc(x) (pp==pbuf+mxs&&(fwrite(pbuf,1,mxs,fp),pp=pbuf),*pp++=(x))
constexpr int maxn=1e5+10,mxs=1<<20;
char buf[mxs],pbuf[mxs],*p1,*p2=p1,*pp=pbuf;
FILE *fo=fopen("industry.in","r"),*fp=fopen("industry.out","w");
int c,n,m,v[maxn*2],hd[maxn],to[maxn*2];
int input(){
	int x=0;
	while(!isdigit(gc()));
	do{
		x*=10;
		x+=*(p1-1)-'0';
	}while(isdigit(gc()));
	return x;
}
void write(int x,char c='\n'){
	static char stc[10];
	int sz=0;
	do{
		stc[sz++]=x%10+'0';
		x/=10;
	}while(x);
	while(sz--){
		pc(stc[sz]);
	}
	pc(c);
}
void add_edge(int i){
	to[i]=hd[v[i^1]];
	hd[v[i^1]]=i;
}
void solve0(){
    while(m--){
        int s=input(),t=input(),o1=input(),o2=input(),r=input();
        if(r==1){
            if(!o1&&!o2) write(s==t);
            else{
                if(s!=t&&o1&&o2) write(2);
                else write(1);
            }
        }
        else{
            if(s==t) write(1);
            write((o1+1)*(o2+1));
        }
    }
}
void solve1(){
	int allst;
	if(v[hd[1]]!=v[hd[2]]) allst=v[hd[3]];
	else allst=v[hd[1]];
	while(m--){
		int s=input(),t=input(),o1=input(),o2=input(),r=input();
		switch(r){
			case 1:
			if(s==t||(o1^o2)){
				write(1);
				break;
			}
			if(o1){
				if(s==allst||t==allst) write(2);
				else write(3);
			}
			else write(0);
			break;
			case 2:
			if(s==t){
				write(1);
				break;
			}
			if(s==allst||t==allst){
				write((o1+1)*(o2+1));
			}
			else{
				if(o1&&o2) write(7);
				if(o1^o2) write(2);
				if(!(o1||o2)) write(0);
			}
			break;
			default:
			if(s==t||!(o1||o2)){
				write(1);
				break;
			}
			if(s==allst||t==allst){
				write((o1+1)*(o2+1));
			}
			else write((o1*2+1)*(o2*2+1));
		}
	}
}
namespace lca{
	int tp[maxn],fa[maxn],hv[maxn],d[maxn];
	void addli(int i){
		for(int j=i;j;j=v[hv[j]]) tp[j]=i;
	}
	int dfs(int i){
	    //write(i);
		int sz=1,mxsz=0;
		for(int j=hd[i];j;j=to[j]){
			//write(fa[i],' ');
			//write(j,' ');
			//write(v[j]);
			if(j==fa[i]) continue;
			fa[v[j]]=j^1;
			d[v[j]]=d[i]+1;
			int szj=dfs(v[j]);
			sz+=szj;
			if(szj>mxsz){
				addli(v[hv[i]]);
				hv[i]=j;
			}
			else addli(v[j]);
		}
		return sz;
	}
	int getlca(int i,int j){
		while(tp[i]!=tp[j]){
			if(d[tp[i]]>d[tp[j]]) i=v[fa[tp[i]]];
			else j=v[fa[tp[j]]];
		}
		return d[i]>d[j]?j:i;
	}
	void solve2(){
		dfs(1);
		addli(1);
		while(m--){
			int s=input(),t=input(),o1=input(),o2=input(),r=input();
			if(r!=1) throw r;
			if(o1&&o2) write(d[s]+d[t]-d[getlca(s,t)]*2+1);
			else write(s==t||o1||o2);
            //fwrite(pbuf,1,pp-pbuf,fp);
		}
	}
}
namespace indu{
	int fa[maxn],sco[maxn],rnk[maxn],ft[maxn],mem[maxn],le[maxn];
	int ls[maxn],rs[maxn],RT,d[maxn],nms[maxn],it,pep[maxn];
	bool cmp(int i,int j){
		int dx=0;
		for(;dx<le[i]&&dx<le[j];++dx){
			if(mem[ft[i]+dx]<mem[ft[j]+dx]) return 1;
			if(mem[ft[i]+dx]>mem[ft[j]+dx]) return 0;
		}
		return le[i]<le[j];
	}
	void begood(int i){
		if(d[ls[i]]<d[rs[i]]) std::swap(ls[i],rs[i]);
		d[i]=d[rs[i]]+1;
	}
	int merge(int i,int j){
		if(!i) return j;
		if(!j) return i;
		if(cmp(i,j)){
			rs[i]=merge(rs[i],j);
			begood(i);
			return i;
		}
		else{
			rs[j]=merge(rs[j],i);
			begood(j);
			return j;
		}
	}
	void dfs(int i){
		for(int j=hd[i];j;j=to[j]){
			if(fa[i]==v[j]) continue;
			fa[v[j]]=i;
			dfs(v[j]);
			++le[i];
		}
		if(!le[i]) RT=merge(RT,i);
		else{
			ft[i]=(it+=le[i]);
			nms[i]=0;
		}
	}
	void getrnk(int i){
		it=RT=0;
		dfs(i);
		int fs=0;
		pep[0]=0;
		while(RT){
			int xx;
			do{
				xx=RT;
				RT=merge(ls[RT],rs[RT]);
				++pep[fs];
				sco[xx]=fs;
				if(xx==i) break;
				mem[ft[fa[xx]]+nms[fa[xx]]]=fs;
				++nms[fa[xx]];
				if(nms[fa[xx]]==le[fa[xx]]) RT=merge(RT,fa[xx]);
			}while(RT&&!cmp(xx,RT));
			pep[++fs]=0;
		}
		for(int j=1;j<fs;++j) pep[j]+=pep[j-1];
		for(int j=1;j<=n;++j){
			rnk[j]=n-pep[sco[j]]+1;
		}
	}
	void solve4(){
		while(m--){
			int s=input(),t=input(),o1=input(),o2=input(),r=input();
			if(o1||o2) throw o1||o2;
			getrnk(s);
			write(rnk[t]<=r);
		}
	}
}
namespace heav{
	int fa[maxn],lo[maxn],dnw=0,heart=0;
	int dfs1(int i){
		int mxd=0;
		bool isg;
		++dnw;
		for(int j=hd[i];j;j=to[j]){
			if(fa[i]==v[j]) continue;
			fa[v[j]]=i;
			int x=dfs1(v[j]);
			if(mxd==x+1) isg=1;
			else if(mxd<x+1){
				mxd=x+1,isg=0;
				lo[i]=v[j];
			}
		}
		--dnw;
		if(mxd==dnw||isg) lo[heart=i]=0;
		else if(mxd<dnw) lo[i]=fa[i];
		return mxd;
	}
	void solve3(){
		dfs1(1);
		if(heart){
			indu::getrnk(heart);
			//write(heart);
		}
		while(m--){
			int s=input(),t=input(),o1=input(),o2=input(),r=input();
			if(o1||o2) throw ">>>";
			write(s==t||t==lo[s]||s==heart&&indu::rnk[t]==2);
		}
	}
}
int main(){
	c=input(),n=input();
	for(int i=1;i<n;++i){
		v[i*2]=input(),v[i*2+1]=input();
		add_edge(i*2),add_edge(i*2+1);
	}
	m=input();
	if(n==2){
		solve0();
		return 0;
	}
	switch(c){
		case 1:
		solve1();
		break;
		case 2:
		lca::solve2();
		break;
		case 3:
		case 4:
		heav::solve3();
		break;
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		indu::solve4();
        break;
	}
	fwrite(pbuf,1,pp-pbuf,fp);
	return 0;
}

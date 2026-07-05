#include<iostream>
#include<unordered_map>
#include<cstring>
using namespace std;
int tc,t,n,m,bd[210],bf[210][2],bw[210][2],f1n,f2n,pd;
unsigned f1[10000000],f2[10000000];
string a;
unordered_map<unsigned,unsigned> p;
void qj(unsigned k){
	if(!k)
		return;
	qj(p[k]);
	cout<<(bf[p[k]/2%(n+1)][1]==k/2%(n+1));
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>tc>>t;
	while(t--){
		cin>>n>>m>>a;
		a=' '+a;
		for(int i=2;i<=n;i++){
			bd[i]=bd[i-1];
			while(a[bd[i]+1]!=a[i] && bd[i])
				bd[i]=bd[bd[i]];
			if(a[bd[i]+1]==a[i])
				bd[i]++;
		}
		for(int i=0;i<=n;i++){
			bf[i][0]=bf[i][1]=bw[i][0]=bw[i][1]=0;
			if(i<n){
				bf[i][a[i+1]-'0']=i+1;
				bw[i][a[i+1]-'0']++;
			}
			if(!i)
				continue;
			int fi=i;
			do{
				fi=bd[fi];
				bf[i][a[fi+1]-'0']=max(bf[i][a[fi+1]-'0'],fi+1);
				bw[i][a[fi+1]-'0']++;
			}while(fi);
		}
		pd=0;
		f2n=1;
		f2[1]=0;
		p.clear();
		p[0]=0;
		while(f2n){
			f1n=f2n;
			f2n=0;
			memcpy(f1+1,f2+1,f1n*4);
			for(int i=1;i<=f1n;i++){
				unsigned kx=f1[i]&1,kw=f1[i]/2%(n+1),kc=f1[i]/2/(n+1)%m,kd=f1[i]/2/(n+1)/m,vx,vw,vc,vd,v;
				//cerr<<kw<<' '<<kc<<' '<<kd<<'\n';
				vw=bf[kw][0];
				vx=kx|(vw==n);
				vc=kc+bw[kw][1];
				vd=kd+vc+bw[kw][0]-(vw==n);
				if(vd<=m){
					v=((vd*m+vc)*(n+1)+vw)*2u+vx;
					if(vd==m && vx){
						p[v]=f1[i];
						qj(v);
						cout<<'\n';
						pd=1;
						f2n=0;
						break;
					}
					if(vc+vd<=m && p.find(v)==p.end()){
						p[v]=f1[i];
						f2[++f2n]=v;
					}
				}
				vw=bf[kw][1];
				vx=kx|(vw==n);
				vc=kc;
				vd=kd+vc+bw[kw][1]-(vw==n);
				if(vd<=m){
					v=((vd*m+vc)*(n+1)+vw)*2u+vx;
					if(vd==m && vx){
						p[v]=f1[i];
						qj(v);
						cout<<'\n';
						pd=1;
						f2n=0;
						break;
					}
					if(vc+vd<=m && p.find(v)==p.end()){
						p[v]=f1[i];
						f2[++f2n]=v;
					}
				}
			}
		}
		if(!pd)
			cout<<"Impossible\n";
	}
	return 0;
}

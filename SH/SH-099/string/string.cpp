#include<bits/stdc++.h>
using namespace std;
const int N=209;
const int K=3009;
int n,k,s[N],t[K];
inline void solveBF(){
	if(n==1&&s[1]==0){
		cout<<"Impossible"<<endl;
		return;
	}
	s[n+1]=-1;
	int len;
	for(len=n;len<=K-9;len++){
		bool ok_ans=0; int cnt_min=1e9+7;
		for(int tl=0;tl<pow(2,len);tl++){
			int now=tl;
			for(int i=1;i<=len;i++){
				t[i]=(now&1);
				now>>=1;
			}
			bool valid=false;
			for(int i=1;i<=len-n+1;i++){
				bool ok=true;
				for(int j=i;j<=i+n-1;j++)
					if(t[j]!=s[j-i+1]){ok=false;break;}
				if(ok){valid=true; break;}
			}
			if(!valid) continue;
			int cnt=0;
			for(int i=1;i<=len;i++){
				bool sim=0;
				int j;
				for(j=i;j<=len;j++)
					if(t[j]==s[j-i+1]&&j-i+1!=n) cnt++;
					else if(t[j]==s[j-i+1]&&j-i+1==n) ;
					else if(t[j]>s[j-i+1]){sim=0;break;}
					else{sim=1; break;}
				if(sim) cnt+=(len-j+1);
				if(cnt>k) break;
			}
			cnt_min=min(cnt_min,cnt);
			//cout<<tl<<" "<<cnt<<endl;
			if(cnt==k) {ok_ans=1; break;}
		}
		if(ok_ans){
			for(int i=1;i<=len;i++) cout<<t[i];
			cout<<endl;
			return;
		}
		if(cnt_min>k){
			cout<<"Impossible"<<endl;
			return;
		}
	}
}
int val[K+1],f[2009],pre[2009],ot[2009];
void solveA(){
	int kmax=0;
	for(int i=1;i<=K-10;i++){
		if(i<n) val[i]=i*(i+1)/2;
		else val[i]=n*(n+1)/2-1+(i-n)*(n-1);
		if(val[i]>k){kmax=i-1;break;}
	}
	for(int i=0;i<=k;i++) f[i]=1e9+7;
	for(int i=n;i<=kmax;i++) f[val[i]]=i+1,pre[i]=0,ot[val[i]]=i;
	for(int i=n*(n+1)/2-1;i<=k;i++)
		for(int j=1;j<=kmax;j++)
			if(i-val[j]>=0){
				if(f[i]<f[i-val[j]]+j+1) continue;
				f[i]=f[i-val[j]]+j+1;
				pre[i]=i-val[j]; ot[i]=j;
			}
	if(f[k]!=1e9+7){
		int i=k;
		while(i!=0){
			for(int y=1;y<=ot[i];y++) cout<<'0';
			i=pre[i];
			if(i!=0) cout<<'1';
		}
		cout<<endl;
	}else{
		cout<<"Impossible"<<endl;
	}
	for(int i=1;i<=2000;i++) val[i]=pre[i]=ot[i]=0;
}
void solve(){
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int c,T;
	cin>>c>>T;
	while(T--){
		//for(int i=1;i<K;i++) s[i]=t[i]=0;
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			char input;
			cin>>input;
			s[i]=input-'0';
		}
		if(c==1||c==2||c==3)
			solveBF();
		if(c==4||c==5||c==6)
			solveA();
		else
			solve();
	}
	return 0;
}

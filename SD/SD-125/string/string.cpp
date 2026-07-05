#if 0
g++ -std=c++14 -pipe -Wall -Wextra $0 -o ${0%.*} $* && time ./${0%.*}
exit
#endif
#include<bits/stdc++.h>
using namespace std;
#define deb(a...) [&](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)
const int maxn=210,maxK=3001, B=33;
const int maxMSK=200*201/2;
bitset<maxK> f[B][maxMSK][2], f_rem[maxK/B+1][maxMSK][2];

int n,k,mc;
char S[maxn];

map<string,int> subid;

int Sid;

basic_string<pair<int,int>>trs[maxMSK];

struct{int lcp;bool bet;}mat[maxMSK];

inline int matlen(int u,int len){
	return mat[u].bet?len:mat[u].lcp;
	// return mat[u].lcp+(mat[u].bet?len-mat[u].lcp:0);
}
void sol_len(int l,int r){
	for(int len=l;len<=r;++len){
		const int cri=len%B,pri=(len-1)%B;

		for(int s=0;s<mc;++s){
			memset(f[cri][s],0,sizeof f[0][0]);
			// deb(s,matlen(s,len));
			for(int ok:{0,1}){
				for(auto[v,c]:trs[s])
					f[cri][s][ok||(s==Sid)]
					|=
					f[pri][v][ok] << matlen(s,len);
			}
		}
	}
}

void out_pas(int len,int s,int ok,int ck){
	// deb(len);
	// assert(len>=0);

	if(!len)return;

	if(len%B == 0){
		memcpy(f[0],f_rem[len/B-1],sizeof f[0]);
		// f[0]=f_rem[len/B-1];
		sol_len(len-B+1,len-1);
	}
	const int pri=(len-1)%B;
	for(auto[v,c]:trs[s])for(int nok:{0,1})if((nok||(s==Sid)) == ok){
		int nk=ck-matlen(s,len);
		if(0<=nk && (f[pri][v][nok][nk])){
			cout<<c;out_pas(len-1,v,nok,nk);return;
		}
	}
}

void sol(){
	cin>>n>>k>>(char(&)[maxn])S[1];
	
	if(n==1 && S[1]=='0'){
		cout<<"Impossible\n";return;
	}

	subid.clear();

	mc=0;
	subid[""s]=mc++;

	for(int l=1;l<=n;++l){
		for(int r=l;r<=n;++r){
			string cur(S+l,S+r+1);
			if(!subid[cur])subid[cur]=mc++;
		}
	}

	for(int i=0;i<mc;++i)trs[i]={};

	memset(mat,0,sizeof mat);

	for(auto[cur,id]:subid){
		if(cur.size()==n){
			mat[id]={.lcp=n-1,.bet=0};Sid=id;
		}else{
			int lcp=0;while(cur[lcp]==S[1+lcp])++lcp;
			mat[id]={.lcp=lcp,.bet=(S[1+lcp]=='1')};
		}

		string nxt="0"+cur;
		while(!subid.count(nxt))nxt.pop_back();
		trs[subid[nxt]]+={id,0};
		// trs[id][0]=subid[nxt];

		nxt="1"+cur;
		while(!subid.count(nxt))nxt.pop_back();
		trs[subid[nxt]]+={id,1};
		// trs[id][1]=subid[nxt];
	}

	for(int i=0;i<mc;++i)sort(trs[i].begin(),trs[i].end());

	memset(f,0,sizeof f);
	f[0][0][0][0]=1;

	memcpy(f_rem[0],f[0],sizeof f[0]);

	//len upbnd!!!???
	for(int len=1;len<=n+k+10;++len){
		sol_len(len,len);

		for(int s=0;s<mc;++s){
			if(f[len%B][s][1][k]){

				out_pas(len,s,1,k);
				cout<<'\n';
				return;

				// cout<<len<<'\n';return;
			}
		}

		if(len%B==0)memcpy(f_rem[len/B],f[0],sizeof f[0]);
	}
	cout<<"Impossible\n";
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	// cerr<<((sizeof f + sizeof f_rem) >> 20);
	ios::sync_with_stdio(0),cin.tie(0);
	int T;cin>>T>>T;while(T--)sol();
}
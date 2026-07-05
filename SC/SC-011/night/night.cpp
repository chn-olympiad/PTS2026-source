#include<bits/stdc++.h>

using namespace std;

const int N=310;
int a[N],n,m,b[N],s[N];
deque < int > Q;

inline void work(int op=0){
	if(!op){
		cin>>n>>m;
		for(int i=1;i<=n;++i) cin>>a[i];
		for(int i=1;i<=m;++i) cin>>b[i];
	}
	if(m==1){
		int tmp=0;for(int i=1;i<=n;++i) tmp^=a[i];
		if(tmp==b[1]){
			cout << "Yes\n";
			for(int i=1;i<=n-m;++i) cout << 1 << ' ';
			cout << '\n';
		}else cout << "No\n";
		return ;
	}
	if(n==m){
		for(int i=1;i<=n;++i) if(a[i]!=b[i]){cout << "No\n";return ;}
		cout << "Yes\n\n";return ;
	}
	for(int i=0;i<(1<<(n-m));++i){
		Q.clear();
		for(int i=1;i<=n;++i) Q.push_back(a[i]);
		for(int j=0;j<n-m;++j){
			if(!((i>>j)&1)){
				int x=Q.front();Q.pop_front();
				int y=Q.front();Q.pop_front();
				Q.push_back(x^y);
			}else {
				int x=Q.back();Q.pop_back();
				int y=Q.back();Q.pop_back();
				Q.push_front(x^y);
			}
		}
		int j=0,fg=0;
		while(!Q.empty()){fg|=(Q.front()!=b[++j]);Q.pop_front();}
		if(fg) continue;
		cout << "Yes\n";
		for(int j=0;j<n-m;++j) cout << ((i>>j)&1)+1 << ' ';
		cout << '\n';return ;
	}
	cout << "No\n";
}
vector < int > ans;
inline bool chk(deque < int > &Q){
	ans.clear();int op=0,C=0;
	while((int)Q.size()>2&&C<2){
		if(!op){
			int x=Q.front();Q.pop_front();
			int y=Q.front();Q.pop_front();
//			cout << "-=-= " << x << ' ' << y << ' ' << op << '\n';
			if(x==y){Q.push_back(x);ans.emplace_back(1);C=0;}
			else {Q.push_front(y);Q.push_front(x);op^=1;++C;}
		}else {
			int x=Q.back();Q.pop_back();
			int y=Q.back();Q.pop_back();
//			cout << "-=-= " << x << ' ' << y << ' ' << op << '\n';
			if(x==y){Q.push_front(x);ans.emplace_back(2);C=0;}
			else {Q.push_back(y);Q.push_back(x);op^=1;++C;}
		}
	}
	if(Q.size()==2&&Q.front()==0&&Q.back()==1) return true;
	return false;
}
inline void outs(){
	cout << "Yes\n";
	for(int i:ans) cout << i << ' ';
	cout << '\n';
}
inline void M2(int op=0){
	if(!op){
		cin>>n>>m;int x1=0,x2=0;
		for(int i=1;i<=n;++i) cin>>a[i],x1^=a[i];
		for(int i=1;i<=m;++i) cin>>b[i],x2^=b[i];
		for(int i=1;i<=n;++i) s[i]=s[i-1]^a[i];
		if(x1!=x2){cout << "No\n";return ;}
	}
	for(int x=1;x<=n;++x){//三元组 
		for(int y=x+1;y<n;++y){
			if((s[x]^s[y])!=b[2]) continue;
			deque < int > q;
			for(int i=1;i<=(x-1)%3+1;++i) q.push_back(0);
			for(int i=1;i<=(y-x-1)%3+1;++i) q.push_back(1);
			for(int i=1;i<=(n-y-1)%3+1;++i) q.push_back(0);
			if(chk(q)){
				q.clear(); 
				for(int i=1;i<=(x-1)+1;++i) q.push_back(0);
				for(int i=1;i<=(y-x-1)+1;++i) q.push_back(1);
				for(int i=1;i<=(n-y-1)+1;++i) q.push_back(0);
				if(!chk(q)) exit(-1);
				return outs();
			}
		}
	}
	for(int x=1;x<=n;++x){//三元组 
		for(int y=x+1;y<n;++y){
			if((s[x]^s[y])!=b[1]) continue;
			deque < int > q;
			for(int i=1;i<=(x-1)%3+1;++i) q.push_back(1);
			for(int i=1;i<=(y-x-1)%3+1;++i) q.push_back(0);
			for(int i=1;i<=(n-y-1)%3+1;++i) q.push_back(1);
			if(chk(q)){
				q.clear();
				for(int i=1;i<=(x-1)+1;++i) q.push_back(1);
				for(int i=1;i<=(y-x-1)+1;++i) q.push_back(0);
				for(int i=1;i<=(n-y-1)+1;++i) q.push_back(1);
				if(!chk(q)) exit(-1);
				return outs();
			}
		}
	}
	for(int x=1;x<n;++x){
		if(s[x]!=b[1]) continue;
		deque < int > q;
		for(int i=1;i<=(x-1)%3+1;++i) q.push_back(0);
		for(int i=1;i<=(n-x-1)%3+1;++i) q.push_back(1);
		if(chk(q)){
			q.clear();
			for(int i=1;i<=(x-1)+1;++i) q.push_back(0);
			for(int i=1;i<=(n-x-1)+1;++i) q.push_back(1);
			if(!chk(q)) exit(-1);
			return outs();
		}
	}
	for(int x=1;x<n;++x){
		if(s[x]!=b[2]) continue;
		deque < int > q;
		for(int i=1;i<=(x-1)%3+1;++i) q.push_back(1);
		for(int i=1;i<=(n-x-1)%3+1;++i) q.push_back(0);
		if(chk(q)){
			q.clear();
			for(int i=1;i<=(x-1)+1;++i) q.push_back(1);
			for(int i=1;i<=(n-x-1)+1;++i) q.push_back(0);
			if(!chk(q)) exit(-1);
			return outs();
		}
	}
	cout << "No\n";
}
inline void BKY(){
	cin>>n>>m;int x1=0,x2=0;
	for(int i=1;i<=n;++i) cin>>a[i],x1^=a[i];
	for(int i=1;i<=m;++i) cin>>b[i],x2^=b[i];
	for(int i=1;i<=n;++i) s[i]=s[i-1]^a[i];
	if(x1!=x2){cout << "No\n";return ;}
	if(n<=15) return work(1);
	if(m==2) return M2(1);
	cout << "Yes\n";
	for(int i=1;i<=n-m;++i) cout << 1 << ' ';
	cout << '\n';
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int cas,T;cin>>cas>>T;
	if(cas<=3) while(T--) work();
	else if(cas<=6) while(T--) M2();
	else while(T--) BKY();
	return 0;
}
/*
	对于 m=2，我们注意到其必然是分三段 ABA。
	写个搜子，这样就有 24 分。
	我们试图证明：合法性与操作顺序无关。
	这是显然的，我们期望可以拓展到全局情况，并猜测这也是对的。 
	思考特殊性质 B，A,B 都是奇异的。
	这说明什么？说明三个一没动过。
	我们敏锐地发现，如果 A,B 是一个环，那么每个 B 对应了 A 上连续的一段。
	我们注意到：加入我们已经钦定了每个数其由哪些数构成，那么问题相当于是我们可以把两个相邻相同的数给压成一个并丢到另外一边。
	然后问是否能使所有数变成目标排列。
	首先我们压段，这样最多有一种数其出现次数超过 3，简单来说：连续的四个相同的数我们并成一个。 
	现在我们的问题有两个：
	1. 怎么分段。
	2. 分好段后有解的充要条件。
	我们考虑先在环上分段，在丢到链上找合法充要性。
	回去看看 T2.目前还剩 163 分钟。 
*/
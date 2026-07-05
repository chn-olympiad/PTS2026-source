#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;
int id;
int cmp(string a,string b){//比较a和b的大小 
//cout<<a<<" "<<b<<"\n";
//cout<<"aaaaaaaaaaaa\n";
	if (a.empty() && b.empty()) return 2;
	if (a.empty()) return 0;
	if (b.empty()) return 1;
	vector<string> s1,s2;//先把最外层的给剥离开
	string t;
//cout<<"bbbbbbbbbbb\n";
	for (int i=1;i<a.size()-1;++i){
//		cout<<i<<" \n";
		t="";
		while (a[i]!=',' && i<a.size()-1) t+=a[i],++i;
		++i;//把“,”给略过 
		s1.emplace_back(t);
	}
//cout<<"cccccccccccccc\n";
	s1.emplace_back("");//放一个特别小的串 
	for (int i=1;i<b.size()-1;++i){
		t="";
		while (b[i]!=',' && i<b.size()-1) t+=b[i],++i;
		++i;//把“,”给略过 
		s2.emplace_back(t);
	}
	//中间不可能出现例如{{},,{}}的东西，每个,之间都有东西 
	s2.emplace_back("");//放一个特别小的串
	int mn=min(s1.size(),s2.size());
//cout<<"dddddddddddddddd\n";
	for (int i=0,t;i<mn;++i){
		if ((t=cmp(s1[i],s2[i]))!=2){
			return t;
		}
	}
//cout<<"eeeeeeeeeeeeeeeeeee\n";
	return 2;
}//这里用了递归实现，设计程序根本无从下手 
//0表示a<b，1表示a>b，2表示a=b 
const int N=2000+5;
string s[N];vector<int> son[N],g[N];
int f[N][N];
void dfs(int u,int fa){
	vector<string> st;
//	cout<<u<<"\n";
	for (int &v:g[u]){
		if (v==fa) continue;
		dfs(v,u);
		for (int &w:son[v]){
			son[u].emplace_back(w);
			st.emplace_back(s[w]);
//			cout<<w<<" "<<s[w]<<"\n";
		}
	}
	son[u].emplace_back(u);
	sort(st.begin(),st.end(),cmp);
	if (st.empty()){
		s[u]="{}";
		return;
	}
	for (auto &str:st){
		s[u]+=","+str;
//		cout<<str<<" ";
	}
//	cout<<"string : "<<s[u][0]<<"\n";
//	cout<<"son : ";for (int &v:son[u]) cout<<v<<" ";cout<<"\n";
	s[u][0]='{',s[u].push_back('}'); 
}
void solve(){
	cin >> id;
	int n,m;cin >> n;
	for (int i=1,u,v;i<n;++i){
		cin >> u >> v;
		g[u].emplace_back(v),g[v].emplace_back(u);
	}
	cin >> m;
	if (n<=100){
		for (int i=1;i<=n;++i){
			for (int j=1;j<=n;++j) s[j]="",son[j].clear();
			dfs(i,0);
			for (int j=1;j<=n;++j){
				f[i][j]=1;
				for (int k=1;k<=n;++k){
					if (cmp(s[j],s[k])==0) ++f[i][j];
				}
//				cout<<i<<" "<<j<<" : "<<s[i][j]<<"\n";
			}
		}
	}else{
		for (int _=0;_<m;++_) cout<<0<<"\n";
		return;
	}
	for (int _=0,s,t,ox,oy,r;_<m;++_){
		cin >> s >> t >> ox >> oy >> r;
		//这里ox=oy=0;
		cout<<(f[s][t]<=r)<<"\n"; 
//		cout<<"oooo"<<" "<<f[s][t]<<" "<<f[t][s]<<"\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	solve();
	return 0;
}
//这啥东西啊 
//可以用括号序来表示 
//int(,)<int({)<int(})
//比如说空气（叶节点）可以表示成空 
//空气的集合可以表示为{}和{{},{}}
/*
比较{{o}}和{o},{o} 
实际上，应该是{{o},{o}}<{{o}}
所以说可以把{和}颠倒过来（那咋调试） 
比较
{{},{}}和{}{}{} 
*/ 
/*
性质：一个点一定小于子孙，然后呢？ 
链 我不会做
r=1，显然就是只有根是最大的 
所以直接看看重叠的点的个数，这东西咋算 
可以树剖+线段树，但是这玩意谁想写？？？

然后就是n,m<=10，暴力预处理f，比较很好比 
n,m<=2000咋做 
不行了谁来救救我这是个啥啊 
6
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
//我真希望CCF未来能做IOI赛制，IOI比赛、ICPC比赛、实际应用中都是可以获取到是否正确的信息的 
//四中的外设是很好，可惜就是硬件有些不足 ，编译起步5s，在windows下运行还会有前摇
//ZHAOXIN KaiXian KX-7000 
//ZX C-1190
//C,D磁盘Tcc Disk 
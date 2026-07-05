#include <bits/stdc++.h>
using namespace std;
int c , n , m , cnt , h[110000] , b[11000][11000] , num , r ;
int read(){
	int x = 0 ;
	char c = getchar() ;
	while(c<'0' || c>'9'){
		c = getchar() ;
	}
	while(c>='0' && c<='9'){
		x = x*10+c-'0' ;
		c = getchar() ; 
	}
	return x ;
}
int d[110000] , f[110000] , son[11000][11000] , same[110000] , sort1[110000] ;
int find(int x){
	if(same[x]==x){
		return x ;
	}
	return same[x] = find(same[x]) ;
}
struct Node{
	int ne , v ;
}a[110000];
void add(int x , int y){
	a[++cnt].v = y ;
	a[cnt].ne = h[x] ;
	h[x] = cnt ;
}
void dfs1(int x){
	for(int i = h[x] ; i ; i = a[i].ne){
		if(a[i].v!=f[x]){
			f[a[i].v] = x ;
			dfs1(a[i].v) ;
			d[x] = max(d[a[i].v]+1,d[x]) ;
			son[x][d[a[i].v]]++ ;
			for(int j = 0 ; j < d[a[i].v] ; j++){
				son[x][j]+=son[a[i].v][j] ;
			}
		}
	}
	return ;
}
bool cmp(int x , int y){
	if(d[x]==d[y]){
		for(long long i = d[x]-1 ; i >= 0 ; i--){
			if(son[x][i]!=son[y][i]){
				return son[x][i] > son[y][i] ;
			}
		}
		same[find(x)] = find(y) ;
		return 0 ;
	}
	return d[x]>d[y] ;
}
void work(int x){
	for(int i = 1 ; i <= n ; i++){
		f[i] = i ;
		d[i] = 0 ;
		memset(son[i],0,sizeof son[i]) ;
		same[i] = i ;
		sort1[i] = i ;
	}
	dfs1(x) ;
	sort(sort1+1,sort1+n+1,cmp) ;
	for(int i = 1 ; i <= n ; i++){
		if(same[find(sort1[i])]==same[find(sort1[i-1])]){
			b[x][sort1[i]] = b[x][sort1[i-1]] ;
		}else{
			b[x][sort1[i]] = i ;
		}
	}
}
int fa[110000] ;
void bfs(int s , int t){
	memset(fa,0,sizeof fa) ;
	fa[s] = s ;
	queue<int> q ;
	while(q.size())q.pop() ;
	q.push(s) ;
	while(q.size()){
		int x = q.front() ;
		q.pop() ;
		for(int i = h[x] ; i ; i = a[i].ne){
			if(a[i].v!=fa[x]){
				fa[a[i].v] = x ;
				q.push(a[i].v) ;
			}
		}
	}
	return ;
}
int main(){
	freopen("industry.in","r",stdin) ;
	freopen("industry.out","w",stdout) ;
	c = read();n = read() ;
	int x , y ;
	for(int i = 1 ; i < n ; i++){
		x = read() ; y = read() ;
		add(x,y) ;
		add(y,x) ;
	}
	for(int i = 1 ; i <= n ; i++){
		work(i) ;
	}
	int s , t , ox , oy ;
	m = read() ;
	for(int i = 1 ; i <= m ; i++){
		s = read() ; t = read() ; ox = read() ; oy = read() , r = read() ;
		num = 0 ;
		if(ox!=0 || oy!=0){
			bfs(s,t) ;
			if(ox==1 && oy==0){
				for(int i = t ;; i = fa[i]){
					if(b[i][t]<=r)num++ ;
					if(i==s)break ;
				}
			}else if(ox==0 && oy==1){
				for(int i = t ; ; i = fa[i]){
					if(b[s][i]<=r)num++ ;
					if(i==s)break ;
				}
			}else{
				for(int i = t ;; i = fa[i]){
					for(int j = t ;; j = fa[j]){
						if(b[i][j]<=r)num++ ;
						if(j==s)break ;
					}
					if(i==s)break ;
				}
			}
		}else if(b[s][t]<=r)num++ ;
		cout << num << endl ;
	}
	return 0 ;
} 

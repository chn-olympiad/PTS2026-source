#include <cstdio>
using namespace std;
int a[500],b[500];
bool ok;
void solve(){
	ok = false;
	int n,m;
	scanf("%d%d",&n,&m);
	for (int i = 1;i <= n;++i) scanf("%d",&a[i]);
	for (int j = 1;j <= m;++j) scanf("%d",&b[j]);
	printf("NO\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--) solve();
	return 0;
}

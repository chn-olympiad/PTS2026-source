#include <bits/stdc++.h>
using namespace std;
#define in(s) freopen(s,"r",stdin)
#define out(s) freopen(s,"w",stdout)
const int N = 205,K = 3005;

int C,T;
int n,k,m;
string s;
bool isa;
int arr[K],las[K];
int minn,mini;

string ve(string str,int x,int y){
	string ans = "";
	for(int i=x;i<=y;i++){
		ans += str[i];
	}
	return ans;
}

void dfs1(int len,string st,bool isi){
	if (1 <= C && C <= 3 && len == 15 || len == 5000 || isa){
		
		return;
	}
	int sum = 0;
	for(int i=0;i<len;i++){
		for(int j=i;j<len;j++){
			string _ = ve(st,i,j);
			if (_ < s){
				sum++;
				if (sum > k)	return;
			}else if (_ == s){
				isi = 1;
			}
		}
	}
	if (sum == k && isi){
		cout << st << "\n";
		isa = 1;
		return;
	}
	dfs1(len+1,st+"0",isi);
	dfs1(len+1,st+"1",isi);
}

void mian(){
	minn = mini = INT_MAX;
	memset(arr,0x3f,sizeof(arr));
	memset(las,0,sizeof(las));
	isa = 0;
	scanf("%d%d",&n,&k);
	cin >> s;
	if (4 <= C && C <= 6){	// B
		if ((n+1)*(n/2.0)-1 > k){
			printf("Impossible\n");
			return;
		}
		m = k-n*(n-1)/2.0;
//		cout << m;
		for(int i=1;i<n;i++){
			arr[int((i+1)*i/2.0)] = i+1;
		}
		for(int i=2;i<=k;i++){
			if (arr[i] <= n)	continue;
			for(int j=1;j<n;j++){
//				cout << j << "\n";
				if (i <= (j+1)*j/2.0)	break;
				if (arr[int(i-(j+1)*j/2.0)]+j+1 < arr[i]){
					las[i] = int(i-(j+1)*j/2.0);
				}
				arr[i] = min(arr[i],arr[int(i-(j+1)*j/2.0)]+j+1);
			}
		}
		arr[0] = 0;
		for(int i=1;i<=k;i++){
//			cout << i << ' ' << arr[i] << ' ' << las[i] << "\n";
		}
		for(int i=1;k-max(1,i-n+2)*(n-1)-(n-1)*(n-2)/2 >= 0;i++){
			if (i+arr[k-max(1,i-n+2)*(n-1)-(n-1)*(n-2)/2] < minn){
				minn = i+arr[k-max(1,i-n+2)*(n-1)-(n-1)*(n-2)/2];
				mini = i;
			}
//			cout << i << ' ' << k-max(1,i-n+2)*(n-1)-(n-1)*(n-2)/2 << ' ' << i+arr[k-max(1,i-n+2)*(n-1)-(n-1)*(n-2)/2] << "\n";
		}
//		cout << (n+1)*(n/2.0)-1 << endl;
//		cout << minn << ' ' << mini << "\n";
		for(int i=1;i<=mini;i++){
			printf("0");
		}
		int tep = k-max(1,mini-n+2)*(n-1)-(n-1)*(n-2)/2;
		while (tep){
			printf("1");
			for(int i=(int)sqrt((tep-las[tep])*2);i;i--){
				printf("0");
			}
			tep = las[tep];
		}
		printf("\n");
	}else if (7 <= C && C <= 9){	// C
		
	}else if (10 <= C && C <= 12){	// D
		
	}else{
		dfs1(0,"",0);
		if (!isa)	printf("Impossible\n");
	}
}

int main(){
	in("string.in");
	out("string.out");
	scanf("%d%d",&C,&T);
	while (T--){
		mian();
	}
	return 0;
}



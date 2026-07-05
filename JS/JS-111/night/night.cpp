#include<bits/stdc++.h>
using namespace std;

int C, T;
int N, M;
vector<int> A, B;

int tmp[205];
int ansdfs = -1;

bool chkdfs(int op){
	int l = 100, r = 100 + N - 1;
	for (int i = 0; i < N; i ++){
		tmp[l + i] = A[i];
	}
	while (op){
		if (op % 4 == 1){
			tmp[++ r] = tmp[l] ^ tmp[l + 1];
			l += 2;
		}else if (op % 4 == 2){
			tmp[-- l] = tmp[r] ^ tmp[r - 1];
			r -= 2;
		}
		op /= 4;
	}
	for (int i = 0; i < M; i ++){
		if (B[i] != tmp[l + i]) return false;
	}
	return true;
}

void dfs(int k, int op){
	if (ansdfs != -1) return;
	if (k == N - M){
		if (chkdfs(op)){
			ansdfs = op;
		}
		return;
	}
	dfs(k + 1, op + (1 << (2 * k)));
	dfs(k + 1, op + (2 << (2 * k)));
}

void solve12(){
	ansdfs = -1;
	dfs(0, 0);
	if (ansdfs != -1){
		printf("Yes\n");
		while (ansdfs){
			printf("%d ", ansdfs % 4);
			ansdfs /= 4;
		}
		printf("\n");
	}else{
		printf("No\n");
	}
}

void solve3(){
	int cur = 0;
	for (auto && k : A){
		cur ^= k;
	}
	if (cur != B.front()){
		printf("No\n");
	}else{
		printf("Yes\n");
		for (int i = 1; i <= N - M; i ++){
			printf("%d ", 1);
		}
		printf("\n");
	}
}

int valA[1005];

void solveA(){
	memset(valA, sizeof(valA), 0);
	valA[0] = A[0];
	for (int i = 1; i < N; i ++){
		valA[i] = valA[i - 1] ^ A[i];
		// cout << valA[i] << " ";
	}
	if (valA[N - 1] != (B[0] ^ B[1])){
		printf("No\n");
		return;
	}
	bool isans = false;
	for (int l = 0; l < N; l ++){
		for (int r = l; r < N; r ++){
			if (isans) break;
			if ((valA[r] ^ (l == 0 ? 0 : valA[l - 1])) == B[0]){ // middle -> left
				int cntl = l, cntr = N - r - 1, cntm = r - l + 1;
				// cout << cntl << "  " << cntm << " " << cntr << "[];;;\n";
				if (cntl + r <= 0) continue; // other -> right
				bool rem = false;
				if (cntr == 0){
					rem = true;
					cntl -= 2, cntr ++;
					if (cntl < 0) continue;
				}
				if (abs(cntl - (cntr - 1)) % 3) continue;
				if ((cntm - 1) % 3) continue;
				// ---
				isans = true;
				printf("Yes\n");
				if (rem) printf("1 ");
				while (cntl > (cntr - 1)){
					printf("1 1 2 ");
					cntl -= 3;
				}
				while (cntl < (cntr - 1)){
					printf("2 2 1 ");
					cntr -= 3;
				}
				while (cntl){
					printf("2 1 ");
					cntl --, cntr --;
				}
				// ----
				while (cntm > 1){
					cntm -= 3;
					printf("1 1 2 ");
				}
				printf("\n");
			}
		}
	}
	
	for (int l = 0; l < N; l ++){
		for (int r = l + 2; r < N; r ++){
			if (isans) break;
			if ((valA[r] ^ (l == 0 ? 0 : valA[l - 1])) == B[1]){ // middle -> right
				int cntl = l, cntr = N - r - 1;
				if (cntl + r <= 0) continue; // other -> left
				bool rem = false;
				if (cntl == 0){
					rem = true;
					cntr -= 2, cntl ++;
					if (cntr < 0) continue;
				}
				if (abs((cntl - 1) - cntr) % 3) continue;
				int cntm = r - l + 1;
				if ((cntm - 1) % 3) continue;
				// ---
				isans = true;
				printf("Yes\n");
				if (rem) printf("1 ");
				while ((cntl - 1) > cntr){
					printf("1 1 2 ");
					cntl -= 3;
				}
				while ((cntl - 1) < cntr){
					printf("2 2 1 ");
					cntr -= 3;
				}
				while (cntr){
					printf("1 2 ");
					cntl --, cntr --;
				}
				// ----
				while (cntm > 1){
					cntm -= 3;
					printf("2 2 1 ");
				}
				printf("\n");
			}
		}
	}
	if (!isans){
		printf("No\n");
	}
}

void solveB(){
	int lasA = 2, curA = 3, curB = 3, val = 0;
	vector<pair<int, int>> ite;
	int maxn = 0;
	while (curA < A.size() && curB < B.size()){
		val ^= A[curA];
		if (val == B[curB] && ((((curA - lasA) - 1) % 3 == 0) && ((curA - lasA) >= 4 || maxn <= 1))){
			val = 0;
			curB ++;
			ite.push_back({lasA + 1, curA});
			maxn = max(maxn, curA - lasA);
			lasA = curA;
			// cout << curA << " <---> " << curB << "\n";
		}
		curA ++;
	}
	if (curB != B.size() || curA != A.size()){
		printf("No\n");
		return;
	}
	maxn = 0;
	bool chk = true;
	for (auto && k : ite){
		int len = k.second - k.first + 1;
		// cout << len << " ";
		if (!((len - 1) % 3 == 0 && (len >= 4 || maxn <= 1)))
			chk = false;
		if (maxn > 1 && len == 1)
			chk = false;
		maxn = max(maxn, len);
	}
	// cout << "\n";
	if (chk == false){
		printf("No\n");
	}else{
		printf("Yes\n");
		int pos = ite.size();
		for (int i = 0; i < ite.size(); i ++){
			if (ite[i].second - ite[i].first + 1 > 1){
				pos = i;
				break;
			}
		}
		int cnt = 0;
		for (int i = ite.size() - 1; i >= pos; i --){
			int len = ite[i].second - ite[i].first + 1;
			while(len > 4){
				printf("2 2 1 ");
				len -= 3;
			}
			printf("2 2 ");
			len -= 2;
			cnt ++;
		}
		for (int i = 1; i <= cnt; i ++){
			printf("1 ");
		}
		printf("\n");
	}
}

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	scanf("%d %d", &C, &T);
	while (T --){
		scanf("%d %d", &N, &M);
		A.clear(), B.clear();
		for (int i = 1; i <= N; i ++){
			int tmp;
			scanf("%d", &tmp);
			A.push_back(tmp);
		}
		for (int i = 1; i <= M; i ++){
			int tmp;
			scanf("%d", &tmp);
			B.push_back(tmp);
		}
		if (C == 3 || M == 1) solve3();
		else if (C <= 2 || N <= 16) solve12();
		else if (C >= 7 && C <= 11) solveB();
		else if (C >= 4 && C <= 6) solveA();
	}
	
	return 0;
}

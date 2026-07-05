#include<iostream>
#include<string>
using namespace std;

int c, T, n, k;
string str;

int countt(string A, string B)
{
	int cnt = 0;
	for(int i = 0; i <= A.size(); i++)
	{
		int j = 0;
		while(1)
		{
			if(j >= B.size()) break;
			if(i + j >= A.size()) break;
			if(A[i + j] != B[j]) break;
			j++;
		}
		if(j >= B.size()) cnt += j - 1;
		else if(i + j >= A.size()) cnt += A.size() - i;
		else if(A[i + j] < B[j]) cnt += A.size() - i;
		else cnt += j;
	}
	cout << "count: " << A << " " << B << " = " << cnt << endl;
	return cnt;
}

string Failure;

bool dfs(string res)
{
	if(Failure.size() && res.size() >= Failure.size()) return 0;
	int ttmp = countt(res, str);
	if(ttmp > k) return 0;
	else if(ttmp == k)
	{
		Failure = res;
//		cout << Failure << endl;
		return 1;
	}
	dfs(res + "0");
	dfs(res + "1");
	return 0;
}

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &c, &T);
	while(T--)
	{
		scanf("%d%d", &n, &k);
		cin >> str;
		
		Failure = ""; 
		int cnt = countt(str, str);
		if(cnt > k)
		{
			printf("Impossible\n");
			continue;
		}
		
		string tmp = str;
		bool fl = 1;
		for(int i = 0; i < n; i++) fl &= (str[i] == '0');
		if(fl)
		{
			for(int i = 1; i <= (k - cnt) / (n - 1); i++) tmp = "0" + tmp;
		}
		else
		{
			for(int i = cnt; i <= k; i += (tmp.size() + 1)) tmp = "0" + tmp;
		}
	
		dfs(tmp);
		for(int i = 1; i <= min(2, (int)(tmp.size() - str.size())); i++)
		{
			tmp = tmp.substr(1, tmp.size() - 1);
			dfs(tmp);
		}
		
		if(Failure.size() == 0) printf("Impossible\n");
		else cout << Failure << endl;
	}
	return 0;
}

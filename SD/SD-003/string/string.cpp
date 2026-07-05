#include <bits/stdc++.h>
using namespace std;
const int N = 210;
int n, kk, c, t;
string ss(int k,int l)
{
	string res = "";
	do
	{
		res += k%2+'0';
		k /= 2;
	}while(k);
	for(int i=0;i<l;i++) res += '0';
	return res;
}
bool ff(string a, string b)
{
	for(int i = 0; i < a.size(); i++) if(a[i]!=b[i]) return a[i]<b[i];
	return 0;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> c >> t;
	while(t--)
	{
		cin >> n >> kk;
		string s;
		cin >> s;
		if(c<=3)
		{
			for(int len = s.size()+1; len <= 10; len++)
			{
				for(int i = 0; i <= len-s.size(); i++)
				{
					int j = len-i-s.size();
					for(int k = 0; k < 1<<len; k++)
					{
						int cnt2 = 0;
						string s3 = ss(k,len-s.size());
						string s2 = "";
						for(int l=1;l<=i;l++) s2 += s3[l-1];
						s2 += s;
						for(int l=1;l<=j;l++) s2 += s3[l-1+i];
						for(int ll=1;ll<=len;ll++)
							for(int l=0;l<s2.size()-ll+1;l++)
							{
								if(s2.substr(l, ll)<s) cnt2++;
							}
						if(cnt2==kk)
						{
							cout << s2 << endl;
							goto f;
						}
					}
				}
			}
			cout << "Impossible\n";
			f:;		
		}
	}
	return 0;
}


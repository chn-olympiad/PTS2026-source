#include <bits/stdc++.h>
using namespace std;

const int N = 505;
const int mod = 998244353;

ifstream fin("string.in",ios_base::in);
ofstream fout("string.out",ios_base::out);
int c,T;
string s;
int main()
{

    ios::sync_with_stdio(0);
    fin.tie(0);
    fout.tie(0);


    fin >> c >> T;
    //if(c == 4 || c== 5 || c==6)
    {
        int n,k;
        for(int i = 1; i <= T; i++)
        {
            fin >> n >> k >> s;
            bool flag = 0;
            for(int j = 1; (2*j-n+2)*(n-1)/2<=k;j++)
                if((2*j-n+2)*(n-1) == k)
            {
                for(int t = 1; t <= j; t++)
                    fout << 0;
                    fout << '\n';
                flag = 1;
            }
            if(flag == 0)
                fout << "Impossible\n";
        }
        return 0;
    }

    fin.close();
    fout.close();
    return 0;
}

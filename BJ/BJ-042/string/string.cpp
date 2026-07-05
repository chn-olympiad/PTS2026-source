#include <bits/stdc++.h>
using namespace std;

int c, T, n, k, cnt, flag, mn, id;
string s, sk;
int sum[2010];

signed main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c >> T;
    for(int i= 1; i <= 2000; i++)
        sum[i] = sum[i - 1] + i;
    while(T--)
    {
        cnt = 0, flag = 0;
        cin >> n >> k;
        getline(cin, s);
        getline(cin, s);
        if(c >= 4 && c <= 6)
        {
            cnt = (n * ( n - 1)) / 2 + n - 1;
            if(cnt > k)
            {
                cout << "Impossible" << endl;
                continue;
            }
            flag = (k - cnt) % (n - 1);
            mn = 1e9, id = flag;
            for(int j = 0; j <= 20; j++)
            {
                int cntk = 0;
                int flagk = flag + (n - 1) * j;
                if(flagk > k - cnt) break;
                for(int i = n - 1; i >= 1; i--)
                    while(sum[i] <= flagk)
                    {
                        cntk += (i + 1);
                        flagk -= sum[i];
                    }
                if(cntk - j + (k - cnt - flag) / (n - 1) < mn) mn = cntk - j + (k - cnt - flag) / (n - 1), id = flag + (n - 1) * j;
            }
            int idk = id;
            for(int i = 2000; i >= 1; i--)
                while(sum[i] <= idk)
                {
                    for(int j = 1; j <= i; j++)
                        printf("0");
                    printf("1");
                    idk -= sum[i];
                }
            for(int i = 1; i <= n + (k - cnt-id) / (n - 1); i++)
                printf("0");
            cout << endl;
        }
        if(c >= 7 && c <= 9)
        {
            cnt = (n * (n - 1)) / 2 + n - 1;
            if(cnt > k)
            {
                cout << "Impossible" << endl;
                continue;
            }
            flag = k - cnt;
            mn = 1e9, id = 0;
            for(int len = 1; len <= 1000 && id != -1; len++)
                for(int i = 1; i <= len && id != -1;i++)
                {
                    int j = len - i;
                    if(sum[i] - sum[n] + sum[j] == flag)
                    {
                        for(int m = 1; m <= i; m++)
                            printf("0");
                        for(int m = 1; m <= n; m++)
                            printf("1");
                        for(int m = 1; m <= j; m++)
                            printf("0");
                        cout << endl;
                        id = -1;
                    }
                    
                }
            if(id == 0) cout << "Impossible" << endl;

        }
    }
    return 0;
}

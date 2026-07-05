#include <bits/stdc++.h>

using namespace std;
const int MAXN = 202;

int c,T;
int n,k;
char s[MAXN];

char t[MAXN];
bool Check(int l,int r)
{
    int ccc = 0;
    for(int i = l;i <= r;i++)
    {
        ccc++;
        if(s[ccc] < t[i])
            return false;
        else if(s[ccc] > t[i])
            return true;
        if(ccc == n) return false;
    }
    return true;
}

bool bbbb;
char res[MAXN];
void Dfs(int step,int len)
{
    if(bbbb) return;
    if(step == len + 1)
    {
        bool bb1 = false;
        for(int l = 1;l <= len && !bb1;l++)
        {
            int r = l + n - 1;
            if(r > len) break;
            int ccc = 0;
            bool bb = true;
            for(int i = l;i <= r && bb;i++)
                if(s[++ccc] != t[i])
                    bb = false;
            if(bb) bb1 = true;
        }
        if(!bb1) return;

        int cnt = 0;
        for(int l = 1;l <= len;l++)
        {
            for(int r = l;r <= len;r++)
            {
                if(Check(l,r)) cnt++;
                else break;
                if(cnt > k) return;
            }
        }
        
        if(cnt == k)
        {
            for(int i = 1;i <= len;i++)
                res[i] = t[i];
            bbbb = true;
            return;
        }

        return;
    }

    t[step] = '1';
    Dfs(step + 1,len);
    if(bbbb) return;
    t[step] = '0';
    Dfs(step + 1,len);
}

int maxl;
vector <int> vec;
vector <int> vec2;
int arr[MAXN * MAXN];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    cin >> c >> T;
    while(T--)
    {
        cin >> n >> k >> s + 1;
        if(c <= 3)
        {
            for(int i = 1;i <= n;i++) t[i] = res[i] = 0;
            bbbb = false;

            bool bb = false;
            for(int len = n;len <= 15;len++)
            {
                Dfs(1,len);
                if(bbbb)
                {
                    bb = true;
                    for(int i = 1;i <= len;i++)
                        cout << res[i];
                    cout << '\n';
                    break;
                }
            }

            if(!bb)
                cout << "Impossible\n";
            continue;
        }

        // if(4 <= c && c <= 6)
        // {
            maxl = 1;
            vec.clear();
            vec2.clear();
            while(true)
            {
                int v = 0;
                if(maxl < n) v = maxl * (maxl + 1) / 2;
                else v = (maxl + maxl - n + 2) * (n - 1) / 2;
                if(v > k) break;
                arr[maxl++] = v;
            }
            maxl--;
            int kk = k;
            int firstt = -1;
            for(int i = maxl;i >= 1 && k > 0;i--)
            {
                while(arr[i] <= k)
                {
                    if(firstt == -1) firstt = i;
                    k -= arr[i];
                    vec.push_back(i);
                }
            }

            firstt--;
            kk -= arr[firstt];
            vec2.push_back(firstt);
            for(int i = firstt;i >= 1 && kk > 0;i--)
            {
                while(arr[i] <= kk)
                {
                    if(firstt == -1) firstt = i;
                    kk -= arr[i];
                    vec2.push_back(i);
                }
            }

            if(vec[0] < n)
            {
                cout << "Impossible\n";
                continue;
            }
            
            int len1 = 0,len2 = 0;
            for(int i = 0;i < vec.size();i++) len1 += vec[i];
            for(int i = 0;i < vec2.size();i++) len2 += vec[i];
            len1 += vec.size() - 1,len2 += vec2.size() - 1;
            // cout << len1 << " " << len2 << endl;
            // for(int i = 0;i < vec.size();i++) cout << vec[i] << " ";
            // cout << endl;
            // for(int i = 0;i < vec2.size();i++) cout << vec2[i] << " ";
            // cout << endl;
            if(len1 <= len2 || vec2[0] < n)
            {                
                for(int i = 0;i < vec.size();i++)
                {
                    for(int j = 0;j < vec[i];j++)
                        cout << 0;
                    if(i != vec.size() - 1)
                        cout << 1;
                }
                cout << '\n';
            }
            else
            {
                for(int i = 0;i < vec2.size();i++)
                {
                    for(int j = 0;j < vec2[i];j++)
                        cout << 0;
                    if(i != vec2.size() - 1)
                        cout << 1;
                }
                cout << '\n';
            }

            continue;
        // }
    }

    return 0;
}
# include <bits/stdc++.h>

using namespace std;

inline int read () {
	int x = 0, f = 1; char ch = getchar();
	while (!isdigit(ch)) {if (ch == '-') f = -1; ch = getchar();}
	while (isdigit(ch)) {x = x * 10 + ch - 48; ch = getchar();}
	return x * f;
}

const int N = 255;

int C, T, n, m, a[N], b[N];

inline void send (int x, int le) {
	printf("Yes\n");
	for (int i = 0; i < le; ++i) {
		printf("%d ", ((x >> i) & 1) + 1);
	}
	putchar('\n');
}

signed main () {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	C = read(); T = read();
	
	while (T --) {
		n = read(); m = read();
		for (int i = 1; i <= n; ++i)
			a[i] = read();
		for (int i = 1; i <= m; ++i)
			b[i] = read();
		
		int le = n - m;
		if (le == 0) {
			bool flag = 1;
			for (int i = 1; i <= n; ++i)
				flag &= (a[i] == b[i]);
			
			printf("%s\n", flag ? "Yes\n" : "No");
			continue;
		}
		
		if (C <= 2) {
		
			deque <int> tmp;
			int tol = (1 << le);
			
			bool flag = 0;
			
			for (int op = 0; op < tol; ++op) {
				tmp.clear();
				for (int i = 1; i <= n; ++i)
					tmp.push_back(a[i]);
				for (int i = 0; i < le; ++i) {
					bool vc = (op >> i) & 1;
					if (vc == 0) {
						int a = tmp.front(); tmp.pop_front();
						int b = tmp.front(); tmp.pop_front();
						tmp.push_back(a ^ b);
					} else {
						int a = tmp.back(); tmp.pop_back();
						int b = tmp.back(); tmp.pop_back();
						tmp.push_front(a ^ b);
					}
				}
				
				bool chk = 1;
				for (int i = 1; i <= m; ++i) {
					int vc = tmp.front(); tmp.pop_front();
					chk &= (vc == b[i]);
				}
				
				if (chk) {
					send(op, le); flag = 1; break;
				}
			}
			
			if (!flag) printf("No\n");
		} else {
			int S1 = 0, S2 = 0;
			for (int i = 1; i <= n; ++i)
				S1 ^= a[i];
			for (int i = 1; i <= m; ++i)
				S2 ^= b[i];
			
			if (S1 == S2) {
				printf("Yes\n");
				for (int i = 1; i <= n - m; ++i) {
					printf("1 ");
				}
				putchar('\n');
			} else {
				printf("No\n");
			}
		}
	}
	
	return 0;
}


//	freopen("night.in", "r", stdin);
//	freopen("night.out", "w", stdout);

// Once upon a time
// Morning glows, scattered lights -
// Shone on you and I, 
// in fading poems, frozen rhymes -
// Our trace is on the breeze, 
// whispers of past reveries
// Please let me linger for now,
// envelop in your sound

// Love in the page is the ink of stories penned,
// No matter how it ends,
// I'll do it all again -

// Oh stay true -
// Blossom as spring renews,
// Dream in colours, every hue
// Tomorrow's height, to tomorrow's life
// I'm walking step beside you

// Oh stay true -,
// Thaw winter's rime anew,
// Woven memories your boon -
// And like a melody, sing a song of re-verie.

// Please stay true,
// Cherish our memory,
// Go with love, your heart's your key -
// As rivers flow, oh as gardens grow
// I hope you - bloom in beauty,

// See you soon -
// After the end of time,
// In the melted frost and rime --

// Now stay true -
// Blossom as spring renews,
// Dream in colours, every hue
// Tomorrow's height, to tomorrow's life
// I'm walking - step beside you,

// Now stay true, -
// Thaw winters rime anew,
// Woven memories your boon -
// And like a melody, sing our reverie --
// And in our memory, pen the end of our - journey .


// To the eventual end of my OI journey;
// printf("Hello, World!");

class Solution {
public:
    using ll = long long;

    struct Line {
        ll m, b;

        ll get(ll x) const {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (__int128)(b.b - a.b) * (b.m - c.m)
             >= (__int128)(c.b - b.b) * (a.m - b.m);
    }

    long long minimumCost(vector<int>& nums,
                          vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> s(n + 1, 0), c(n + 1, 0);

        for (int i = 0; i < n; i++) {
            s[i + 1] = s[i] + nums[i];
            c[i + 1] = c[i] + cost[i];
        }

        const ll INF = LLONG_MAX / 4;

        vector<ll> dp(n + 1, INF);
        dp[0] = 0;

        ll ans = INF;

        for (int j = 1; j <= n; j++) {
            vector<ll> ndp(n + 1, INF);
            deque<Line> dq;

            for (int r = j; r <= n; r++) {
                int l = r - 1;

                if (dp[l] != INF) {
                    Line nw = {-c[l], dp[l]};

                    while (dq.size() >= 2 &&
                           bad(dq[dq.size() - 2], dq.back(), nw)) {
                        dq.pop_back();
                    }

                    dq.push_back(nw);
                }

                ll x = s[r] + 1LL * k * j;

                while (dq.size() >= 2 &&
                       dq[1].get(x) <= dq[0].get(x)) {
                    dq.pop_front();
                }

                ndp[r] = x * c[r] + dq.front().get(x);
            }

            ans = min(ans, ndp[n]);
            dp.swap(ndp);
        }

        return ans;
    }
};
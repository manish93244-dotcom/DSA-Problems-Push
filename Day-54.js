class Solution {
    findNthTerm(n, arr) {
        const MOD = 1000000007n;
        const PHI = MOD - 1n;
        const k = arr.length;

        if (n < k) {
            return Number(((BigInt(arr[n]) % MOD) + MOD) % MOD);
        }

        const modPow = (base, exp) => {
            let res = 1n;
            let b = ((BigInt(base) % MOD) + MOD) % MOD;
            let e = exp;

            if (b === 0n) {
                return e === 0n ? 1n : 0n;
            }

            while (e > 0n) {
                if (e & 1n) res = (res * b) % MOD;
                b = (b * b) % MOD;
                e >>= 1n;
            }
            return res;
        };

        // Computes e[n][j] in O(n) time and O(k) space using a circular window
        const expForBasis = (j) => {
            if (n === j) return 1n;
            if (n < k) return 0n;

            const win = new BigInt64Array(k);
            win[j % k] = 1n;
            let sum = 1n;

            // Advance window from index k up to n
            let ptr = 0;
            // Seed first k terms: e[0..k-1][j]
            const init = new BigInt64Array(k);
            init[j] = 1n;
            let total = 0n;
            for (let t = 0; t < k; t++) {
                win[t] = init[t];
                total = (total + init[t]) % PHI;
            }

            for (let i = k; i <= n; i++) {
                const nextVal = total;
                const oldVal = win[ptr];
                total = (total + nextVal - oldVal + PHI) % PHI;
                win[ptr] = nextVal;
                ptr = (ptr + 1) % k;
                if (i === n) return nextVal;
            }

            return 0n;
        };

        let ans = 1n;
        for (let j = 0; j < k; j++) {
            const exp = expForBasis(j);
            ans = (ans * modPow(arr[j], exp)) % MOD;
        }

        return Number(ans);
    }
}
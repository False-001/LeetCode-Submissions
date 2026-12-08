/**
 * @param {Function} fn
 * @param {number} t
 * @return {Function}
 */
var timeLimit = function(fn, t) {
    
    return async function(...args) {
        return new Promise((resolve, reject) => {
            // Set up a timer to reject if the time limit is reached
            const id = setTimeout(() => {
                reject("Time Limit Exceeded");
            }, t);

            // Execute the original async function
            fn(...args)
                .then((res) => {
                    clearTimeout(id); // Clear timeout to prevent memory leaks
                    resolve(res);
                })
                .catch((err) => {
                    clearTimeout(id); // Clear timeout to prevent memory leaks
                    reject(err);
                });
        });
    }
};

/**
 * const limited = timeLimit((t) => new Promise(res => setTimeout(res, t)), 100);
 * limited(150).catch(console.log) // "Time Limit Exceeded" at t=100ms
 */

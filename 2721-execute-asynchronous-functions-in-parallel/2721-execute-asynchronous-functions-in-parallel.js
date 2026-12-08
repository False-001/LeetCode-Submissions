/**
 * @param {Array<Function>} functions
 * @return {Promise<any>}
 */
var promiseAll = function(functions) {
    return new Promise((resolve, reject) => {
        const n = functions.length;
        if (n === 0) {
            resolve([]);
            return;
        }

        const results = new Array(n);
        let resolvedCount = 0;

        functions.forEach((fn, index) => {
            // Invoke the function to start execution in parallel
            fn()
                .then((value) => {
                    results[index] = value; // Preserve original index ordering
                    resolvedCount++;

                    // Once all promises resolve successfully, resolve the wrapper
                    if (resolvedCount === n) {
                        resolve(results);
                    }
                })
                .catch((error) => {
                    // Reject immediately if any single promise fails
                    reject(error);
                });
        });
    });
};

/**
 * const promise = promiseAll([() => new Promise(res => res(42))])
 * promise.then(console.log); // [42]
 */

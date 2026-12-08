/**
 * @param {Function} fn
 * @param {number} t milliseconds
 * @return {Function}
 */
var debounce = function(fn, t) {
    let timeoutId = null;
    
    return function(...args) {
        // Cancel the previous scheduled execution if it exists
        if (timeoutId !== null) {
            clearTimeout(timeoutId);
        }
        
        // Schedule a new execution window
        timeoutId = setTimeout(() => {
            fn(...args);
            timeoutId = null; // Clean up the reference after execution
        }, t);
    };
};

/**
 * const log = debounce(console.log, 100);
 * log('Hello'); // cancelled
 * log('Hello'); // cancelled
 * log('Hello'); // logged at t=100ms
 */

function setCookie() {
    document.cookie = "webserv=test_cookie; path=/";
    document.getElementById("cookie-output").innerText = "Cookie set!";
}

function showCookie() {
    document.getElementById("cookie-output").innerText =
        "Current cookies: " + document.cookie;
}

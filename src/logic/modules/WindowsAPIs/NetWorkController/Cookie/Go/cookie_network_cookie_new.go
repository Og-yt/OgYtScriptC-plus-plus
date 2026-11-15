package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"log"
	"net/http"
	"net/http/cookiejar"
	"net/http/httptest"
	"net/url"
)

//export CookieNew
func CookieNew(pcookieName *C.char, pcookieValue1 *C.char, pcookieValue2 *C.char) C.int {
	cookieName := C.GoString(pcookieName)
	cookieValue1 := C.GoString(pcookieValue1)
	cookieValue2 := C.GoString(pcookieValue2)

	ts := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if cookie, err := r.Cookie(cookieName); err != nil {
			http.SetCookie(w, &http.Cookie{
				Name:  cookieName,
				Value: cookieValue1,
			})
		} else {
			cookie.Value = cookieValue2
			http.SetCookie(w, cookie)
		}
	}))
	defer ts.Close()

	u, err := url.Parse(ts.URL)
	if err != nil {
		log.Fatal(err)
	}

	jar, err := cookiejar.New(nil)
	if err != nil {
		log.Fatal(err)
	}

	client := &http.Client{
		Jar: jar,
	}
	if _, err = client.Get(u.String()); err != nil {
		log.Fatal(err)
	}

	fmt.Println("After 1st request:")
	for _, cookie := range jar.Cookies(u) {
		fmt.Printf(" %s:%s\n", cookie.Name, cookie.Value)
	}

	if _, err = client.Get(u.String()); err != nil {
		log.Fatal(err)
	}

	fmt.Println("After 2nd request:")
	for _, cookie := range jar.Cookies(u) {
		fmt.Printf(" %s:%s\n", cookie.Name, cookie.Value)
	}

	return C.int(0)
}

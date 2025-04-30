package main

import "fmt"

type StringOrInt interface {
	isStringOrInt()
}

type Str struct {
	Value string
}

func (Str) isStringOrInt() {}

type Int struct {
	Value int
}

func (Int) isStringOrInt() {}

func main() {
	str := "Hi!"
	var x StringOrInt = Str{Value: str}
	y := &x

	if s, ok := x.(Str); ok {
		*y = Int{Value: 1}
		fmt.Println("x says:", s.Value)
	}
}

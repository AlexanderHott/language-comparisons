package main

import "fmt"

// 1. invalid recursive type: Node refers to itself [InvalidDeclCycle]
// type Node struct {
//   val  int
//   next Node
// }

type Node struct {
	val  int
	next *Node
}

func Test1() {
	head := Node{
		// this is an impressive error message:
		val: 1, // 1. unused write to field val [default]
		next: &Node{
			val:  2,
			next: nil,
		},
	}
	fmt.Println(head.next.val)
}

; RUN: llc < %s -mtriple=x86_64-unknown-none-elf | FileCheck %s
; RUN: llc < %s -mtriple=amd64-projectsilica-silica | FileCheck %s
; RUN: llc < %s -mtriple=x86_64-pc-windows-msvc | FileCheck %s --check-prefix=WIN

; A function that neither returns nor unwinds saves no register for its
; caller. The frame pointer it was asked to keep still links the frames.

declare i64 @value()
declare void @use(i64, i64)

define void @never_returns() noreturn nounwind {
; CHECK-LABEL: never_returns:
; CHECK-NOT:   pushq %r{{b|1}}
; CHECK:       callq value
; CHECK:       callq use
; WIN-LABEL:   never_returns:
; WIN:         pushq
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  unreachable
}

define void @keeps_frame_pointer() noreturn nounwind "frame-pointer"="all" {
; CHECK-LABEL: keeps_frame_pointer:
; CHECK:       pushq %rbp
; CHECK-NEXT:  movq %rsp, %rbp
; CHECK-NOT:   pushq %r{{b|1}}
; CHECK:       callq use
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  unreachable
}

define void @may_be_unwound_through() noreturn nounwind uwtable {
; CHECK-LABEL: may_be_unwound_through:
; CHECK:       pushq %rbx
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  unreachable
}

define void @may_throw() noreturn {
; CHECK-LABEL: may_throw:
; CHECK:       pushq %rbx
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  unreachable
}

define void @returns() nounwind {
; CHECK-LABEL: returns:
; CHECK:       pushq %rbx
; CHECK:       popq %rbx
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  ret void
}

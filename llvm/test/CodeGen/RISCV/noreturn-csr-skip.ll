; RUN: llc < %s -mtriple=riscv64 -mattr=+m,+a,+f,+d,+c -target-abi=lp64d | FileCheck %s
; RUN: llc < %s -mtriple=riscv64-projectsilica-silica -mattr=+m,+a,+f,+d,+c -target-abi=lp64d | FileCheck %s

; A function that neither returns nor unwinds saves no register for its
; caller. The frame pointer it was asked to keep still links the frames.

declare i64 @value()
declare void @use(i64, i64)

define void @never_returns() noreturn nounwind {
; CHECK-LABEL: never_returns:
; CHECK-NOT:   {{sd s[0-9]}}
; CHECK:       call value
; CHECK:       call use
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  unreachable
}

define void @keeps_frame_pointer() noreturn nounwind "frame-pointer"="all" {
; CHECK-LABEL: keeps_frame_pointer:
; CHECK:       {{sd s0}}
; CHECK-NOT:   {{sd s[1-9]}}
; CHECK:       call use
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  unreachable
}

define void @may_be_unwound_through() noreturn nounwind uwtable {
; CHECK-LABEL: may_be_unwound_through:
; CHECK:       {{sd s[0-9]}}
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  unreachable
}

define void @returns() nounwind {
; CHECK-LABEL: returns:
; CHECK:       {{sd s[0-9]}}
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  ret void
}

; RUN: llc < %s -mtriple=aarch64-unknown-none | FileCheck %s
; RUN: llc < %s -mtriple=aarch64-projectsilica-silica | FileCheck %s

; A function that neither returns nor unwinds saves no register for its
; caller. The frame pointer it was asked to keep still links the frames.

declare i64 @value()
declare void @use(i64, i64)

define void @never_returns() noreturn nounwind {
; CHECK-LABEL: never_returns:
; CHECK-NOT:   {{st[rp].*x19}}
; CHECK:       bl value
; CHECK:       bl use
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  unreachable
}

define void @keeps_frame_pointer() noreturn nounwind "frame-pointer"="all" {
; CHECK-LABEL: keeps_frame_pointer:
; CHECK:       {{stp x29, x30}}
; CHECK-NOT:   {{st[rp].*x19}}
; CHECK:       bl use
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  unreachable
}

define void @may_be_unwound_through() noreturn nounwind uwtable {
; CHECK-LABEL: may_be_unwound_through:
; CHECK:       {{st[rp].*x19}}
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  unreachable
}

define void @returns() nounwind {
; CHECK-LABEL: returns:
; CHECK:       {{st[rp].*x19}}
  %a = call i64 @value()
  %b = call i64 @value()
  call void @use(i64 %a, i64 %b)
  ret void
}

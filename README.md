# Firelink (Archived)

This repository has been archived.

## Why

The original Firelink was a C++ library focused on asynchronous sockets, built around a higher-level `Socket` abstraction and a threadpool-oriented `IOCore`.

While working on Linux `io_uring` support it became clear that the existing architecture was too tightly coupled to the Windows threadpool model. Adapting it cleanly to both IOCP and `io_uring` would have required rewriting most of the core anyway.

Rather than force a major redesign into the existing codebase, the project is being restarted from scratch.

## What’s next

A new Firelink is being built with a different foundation:

- Low-level I/O engine written in C
- Modern C++ user-facing interface
- Windows backend: I/O Completion Ports (IOCP)
- Linux backend: `io_uring`
- Explicit submit / poll / cancel model

The goal is a high-performance, reliable asynchronous I/O engine that can scale to very large numbers of connections and be straightforward to integrate into other projects.

The new repository will reuse the Firelink name.

## Status

This repository is read-only and will not receive further updates.  
It is kept for reference only.

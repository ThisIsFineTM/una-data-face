<!--
Draft for https://github.com/UNAWatch/una-sdk/issues. Not submitted.
Checked against una-sdk commit 1b8994f8.
-->

# Feature request: let apps read the phone notification count

## Summary

Please give apps a way to read how many phone notifications the watch is holding.
An unread count is enough for the first version. Notification titles and bodies
are not needed.

## Use case

I am building a watch face that shows many readings at once. The watch already
receives notifications and lists them under Notifications in the Glances menu,
but a watch face has no way to show that any are waiting.

## What the SDK offers today

- `IAppCapabilities::enablePhoneNotification(bool)` turns notification display on
  or off while an app runs.
- I found no message, sensor type, interface or shared file that reports a count.

The Architecture Deep Dive lists an iOS ANCS Notification Service in the
firmware, so the watch appears to have the data already.

## Proposed API

Either of these would work. The maintainers will know which fits the kernel.

1. **A request message**, like `RequestSystemSettings`, whose reply carries the
   current count. An app polls it when it wants to.
2. **A sensor type**, for example `NOTIFICATION_COUNT`, that publishes when the
   count changes. A watch face then updates without polling, which is better for
   battery life.

Option 2 suits a watch face better.

## Behavior to define

- Whether the count means unread notifications or all that are listed.
- When the count goes down: cleared on the watch, cleared on the phone, or both.
- What an app reads when no phone is connected: an error or "unknown" is more
  useful than zero.
- Whether Android phones are supported as well as iOS.

## Privacy

A count reveals nothing about what the notifications say. If content is ever
exposed, it should be a separate capability that the user approves.

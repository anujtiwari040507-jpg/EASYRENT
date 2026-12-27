ALTER TABLE listings ADD COLUMN moderated INTEGER NOT NULL DEFAULT 0;
--> statement-breakpoint
CREATE TABLE admin_sessions (token TEXT PRIMARY KEY, expires INTEGER NOT NULL, name TEXT NOT NULL);
--> statement-breakpoint
CREATE TABLE disputes (id TEXT PRIMARY KEY,booking_id TEXT NOT NULL REFERENCES bookings(id),reporter_id TEXT NOT NULL REFERENCES users(id),reason TEXT NOT NULL,status TEXT NOT NULL DEFAULT 'Open' CHECK(status IN ('Open','Resolved')),resolution TEXT,created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,resolved_at TEXT,resolved_by TEXT);
--> statement-breakpoint
CREATE UNIQUE INDEX one_open_dispute_per_reporter ON disputes(booking_id,reporter_id) WHERE status='Open';
--> statement-breakpoint
CREATE TABLE admin_audit (id TEXT PRIMARY KEY,actor TEXT NOT NULL,action TEXT NOT NULL,target TEXT NOT NULL,detail TEXT NOT NULL,created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);

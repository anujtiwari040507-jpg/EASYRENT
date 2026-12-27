CREATE TABLE users (id TEXT PRIMARY KEY, name TEXT NOT NULL, email TEXT UNIQUE, password_hash TEXT, salt TEXT, role TEXT NOT NULL CHECK(role IN ('renter','owner')), demo INTEGER NOT NULL DEFAULT 0, created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);
--> statement-breakpoint
CREATE TABLE sessions (token TEXT PRIMARY KEY, user_id TEXT NOT NULL REFERENCES users(id), expires INTEGER NOT NULL);
--> statement-breakpoint
CREATE TABLE listings (id TEXT PRIMARY KEY, owner_id TEXT NOT NULL REFERENCES users(id), name TEXT NOT NULL, category TEXT NOT NULL, description TEXT NOT NULL, location TEXT NOT NULL, rate INTEGER NOT NULL CHECK(rate>0), quantity INTEGER NOT NULL CHECK(quantity>=0), image TEXT NOT NULL DEFAULT '', active INTEGER NOT NULL DEFAULT 1, demo INTEGER NOT NULL DEFAULT 0, created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);
--> statement-breakpoint
CREATE TABLE bookings (id TEXT PRIMARY KEY, listing_id TEXT NOT NULL REFERENCES listings(id), renter_id TEXT NOT NULL REFERENCES users(id), start_date TEXT NOT NULL,end_date TEXT NOT NULL,days INTEGER NOT NULL CHECK(days>0),rate INTEGER NOT NULL CHECK(rate>0),total INTEGER NOT NULL CHECK(total>0),status TEXT NOT NULL CHECK(status IN ('Pending','Approved','Rejected','Paid','Cancelled')),method TEXT,receipt_id TEXT,paid_at TEXT,created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);
--> statement-breakpoint
CREATE INDEX booking_renter ON bookings(renter_id);
--> statement-breakpoint
CREATE INDEX booking_listing ON bookings(listing_id);
--> statement-breakpoint
CREATE TRIGGER prevent_overbooking BEFORE UPDATE OF status ON bookings WHEN NEW.status='Paid' AND OLD.status!='Paid' BEGIN SELECT CASE WHEN (SELECT quantity FROM listings WHERE id=NEW.listing_id)<1 OR (SELECT active FROM listings WHERE id=NEW.listing_id)!=1 THEN RAISE(ABORT,'Item no longer available') END; END;
--> statement-breakpoint
CREATE TRIGGER reserve_paid_inventory AFTER UPDATE OF status ON bookings WHEN NEW.status='Paid' AND OLD.status!='Paid' BEGIN UPDATE listings SET quantity=quantity-1 WHERE id=NEW.listing_id; END;

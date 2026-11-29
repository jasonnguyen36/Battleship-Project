#include <gtest/gtest.h>

#include <deque>
#include <string>
#include <vector>

#include "remote_match.h"

// Make a fake conenction to a barebones test since we cant do muc hwithout real server
class FakeConnection : public LineConnection
{
public:

    // makign this a double ended queue so i can add lines at beginning and end
	std::deque<std::string> lines;
	std::vector<std::string> sent;

    // Read the line output from front and pop it over to our lines queue so we can process that command
	Status readLine(std::string& out) override
	{
		if (lines.empty()) return Status::NetworkError;
		out = lines.front();
		lines.pop_front();
		return Status::Ok;
	}

    // Writing a line for pushback whatever has been sent so we knwo where we are
	Status writeLine(const std::string& line) override
	{
		sent.push_back(line);
		return Status::Ok;
	}
};

// Testing remote match with some staff based code, we expect that our match info will return okay and then out board is actuall made
TEST(RemoteMatch, Start)
{
	FakeConnection conn;
	conn.lines = { "WELCOME team", "MATCH g_1 staff-random", "CONFIG g_1 BOARD 5 5 FLEET 3 2" };
	RemoteMatch match(conn, "local", "staff-random", 5);

	MatchInfo info;
	EXPECT_EQ(match.start(info), Status::Ok);
	EXPECT_EQ(info.config.boardWidth, 5);
    // we get unsigned back so gotta have 2u here i learnt that the hard way
	EXPECT_EQ(info.config.fleetLengths.size(), 2u);

    // Sent this first so we check to see if its there
	EXPECT_EQ(conn.sent[0], "HELLO v1 local");
}

// Pass onto the next event to process these correctly.
TEST(RemoteMatch, NextEvent)
{
    // make a fake conn and pass some server lines for dummy test, and then send oiver next event to see the status of them such as length and outcomes
    // also cgoing to test to see if illegal shots like errors and giberish return stupid things
	FakeConnection conn;
	conn.lines = { "RESULT 1 4 SUNK 2", "ERROR ILLEGAL_SHOT", "IMSOTICKLISH" };
	RemoteMatch match(conn, "local", "staff-random", 5);
	MatchEvent me;

	EXPECT_EQ(match.nextEvent(me), Status::Ok);
	EXPECT_EQ(me.outcome, ShotOutcome::Sunk);
	EXPECT_EQ(me.sunkLength, 2);

	EXPECT_EQ(match.nextEvent(me), Status::InvalidArgument);
	EXPECT_EQ(match.nextEvent(me), Status::ProtocolError); 
}
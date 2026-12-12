#pragma once

class IGrabbable
{
public:

	virtual ~IGrabbable() = default;

	// ”²‚¯o‚·‚Æ‚«‚Ìˆ—
	virtual void GrabRelease() = 0;

	// ”²‚¯o‚³‚¹‚Ä‚Æ‚¢‚¤’Ê’m‚ğ‘—‚é
	virtual const bool GrabReleaseRequest() const = 0;

};
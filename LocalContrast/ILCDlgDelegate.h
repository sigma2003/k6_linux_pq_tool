#pragma once
class ILCDlgDelegate
{
public:
	virtual ~ILCDlgDelegate() = default;

	virtual int GetSyncDelegate() = 0;
	virtual void SetValueDelegate() = 0;
};

